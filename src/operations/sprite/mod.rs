use crate::settings::projection::SPRITE_HEIGHT_TILES;
use crate::{Cell, Map, Rectangle, TILE_SIZE, Vector2, projection::Projection};
use std::ffi::c_int;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ProjectedSprite {
    pub(crate) depth: f32,
    bounds: Rectangle,
}

#[repr(C)]
#[derive(Default)]
pub struct SpriteStrip {
    src: Rectangle,
    dst: Rectangle,
}

fn center(cell: &Cell) -> Vector2 {
    Vector2 {
        x: (cell.x as f32 + 0.5) * TILE_SIZE,
        y: (cell.y as f32 + 0.5) * TILE_SIZE,
    }
}

#[unsafe(export_name = "SpriteCenter")]
pub extern "C" fn sprite_center(map: &Map, index: c_int) -> Vector2 {
    center(&map.sprites[index as usize])
}

#[unsafe(export_name = "ProjectSprites")]
pub extern "C" fn project_sprites(
    map: &Map,
    p: Projection,
    image: Vector2,
    visible: *mut ProjectedSprite,
) -> c_int {
    let view = p.view;
    let (forward_y, forward_x) = p.angle.sin_cos();
    let mut count = 0;
    for cell in map.sprites.iter().take(map.sprite_count as usize) {
        let pos = center(cell);
        let dx = pos.x - p.origin.x;
        let dy = pos.y - p.origin.y;
        let depth = dx * forward_x + dy * forward_y;
        if depth < 1.0 {
            continue;
        }
        let lateral = dy * forward_x - dx * forward_y;
        let scale = p.distance / depth;
        let x = view.x + view.width / 2.0 + lateral * scale;
        let height = TILE_SIZE * SPRITE_HEIGHT_TILES * scale;
        let width = height * image.x / image.y;
        let floor = crate::terrain::underfoot(map, pos);
        let bounds = Rectangle {
            x: x - width / 2.0,
            y: p.row(floor, depth) - height,
            width,
            height,
        };
        if bounds.x + width <= view.x || bounds.x >= view.x + view.width {
            continue;
        }
        // C supplies MAX_SPRITES writable slots. Initialize only the visible prefix.
        unsafe {
            visible.add(count).write(ProjectedSprite { depth, bounds });
        }
        count += 1;
    }
    if count > 1 {
        // Only the initialized prefix is read. Preserve map order at equal depth.
        let sprites = unsafe { std::slice::from_raw_parts_mut(visible, count) };
        sprites.sort_by(|a, b| b.depth.total_cmp(&a.depth));
    }
    count as c_int
}

#[unsafe(export_name = "ClipSprite")]
pub extern "C" fn clip_sprite(
    sprite: ProjectedSprite,
    image: Vector2,
    x: f32,
    strip_width: c_int,
    wall_depth: f32,
    clip_row: i32,
) -> SpriteStrip {
    let b = sprite.bounds;
    let left = x.max(b.x);
    let right = (x + strip_width as f32).min(b.x + b.width);
    let height = b.height.min(clip_row as f32 - b.y);
    if left >= right || sprite.depth >= wall_depth || height <= 0.0 {
        return SpriteStrip::default();
    }
    let ratio = image.x / b.width;
    SpriteStrip {
        src: Rectangle {
            x: (left - b.x) * ratio,
            y: 0.0,
            width: (right - left) * ratio,
            height: image.y * (height / b.height),
        },
        dst: Rectangle {
            x: left,
            y: b.y,
            width: right - left,
            height,
        },
    }
}
