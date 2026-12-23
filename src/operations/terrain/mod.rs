use crate::artwork::terrain::{RISER_COLOR, ground_color, water};

use crate::settings::terrain::*;

use crate::{Color, Map, TILE_SIZE, Vector2, projection::Projection};

pub(crate) fn height(level: i8) -> f32 {
    if level < 0 {
        -PUDDLE_DEPTH
    } else {
        level as f32 * STEP
    }
}

#[unsafe(export_name = "GroundHeight")]
pub extern "C" fn underfoot(map: &Map, position: Vector2) -> f32 {
    let x = (position.x / TILE_SIZE) as usize;
    let y = (position.y / TILE_SIZE) as usize;
    height(map.ground[y][x])
}

// Collision uses the actual support height, never the interpolated camera.
#[unsafe(export_name = "CanStep")]
pub extern "C" fn can_step(map: &Map, from: Vector2, x: i32, y: i32) -> bool {
    x >= 0
        && x < map.width
        && y >= 0
        && y < map.height
        && height(map.ground[y as usize][x as usize]) - underfoot(map, from) <= STEP
}

#[unsafe(export_name = "FollowGround")]
pub extern "C" fn follow_ground(map: &Map, position: Vector2, elevation: f32, dt: f32) -> f32 {
    follow_height(underfoot(map, position), elevation, dt)
}

#[unsafe(export_name = "FollowHeight")]
pub extern "C" fn follow_height(target: f32, elevation: f32, dt: f32) -> f32 {
    let travel = CAMERA_SPEED * dt.max(0.0);
    elevation + (target - elevation).clamp(-travel, travel)
}

#[repr(C)]
pub struct GroundSpan {
    top: i32,
    color: Color,
    projection_scale: f32,
}

struct Column<'a> {
    view: Projection,
    direction: Vector2,
    cosine: f32,
    phase: f32,
    bottom: i32,
    spans: &'a mut [std::mem::MaybeUninit<GroundSpan>],
    count: usize,
}

impl Column<'_> {
    // Nearer ground has already covered everything below bottom. Each span
    // consumes at least one row, so view.height entries always suffice.
    fn paint(&mut self, top: i32, color: Color, projection_scale: f32) {
        if top >= self.bottom {
            return;
        }
        self.spans[self.count].write(GroundSpan {
            top,
            color,
            projection_scale,
        });
        self.count += 1;
        self.bottom = top;
    }

    fn visit(&mut self, level: i8, enter: f32, exit: f32) {
        let p = self.view;
        let z = height(level);
        let near = p.row(z, enter * self.cosine) as i32;
        let far = p.row(z, exit * self.cosine) as i32;
        // A rise exposes its vertical face. A drop hides the next tread
        // until its projected surface clears the nearer edge.
        self.paint(near, Color::rgb(RISER_COLOR), 0.0);
        if far >= self.bottom {
            return;
        }
        if level >= 0 {
            let scale = (p.eye() - z) * p.distance / TILE_SIZE;
            self.paint(far, ground_color(level as i32), scale);
            return;
        }

        let horizon = p.view.y + p.view.height * 0.5;
        let numerator = (p.eye() - z) * p.distance / self.cosine;
        let mut last = None;
        for row in (far..self.bottom).rev() {
            let distance = numerator / (row as f32 + 0.5 - horizon);
            let x = p.origin.x + distance * self.direction.x;
            let y = p.origin.y + distance * self.direction.y;
            let color = water(x, y, self.phase);
            if let Some(previous) = last {
                if previous != color {
                    self.paint(row + 1, previous, 0.0);
                }
            }
            last = Some(color);
        }
        if let Some(color) = last {
            self.paint(far, color, 0.0);
        }
    }
}

#[unsafe(export_name = "CastViewRay")]
pub extern "C" fn cast_view_ray(
    map: &Map,
    view: Projection,
    angle: f32,
    phase: f32,
    walls: &mut std::mem::MaybeUninit<crate::raycaster::RayLayers>,
    spans: *mut std::mem::MaybeUninit<GroundSpan>,
    sprites: *const crate::sprite::ProjectedSprite,
    sprite_count: i32,
    clip_rows: *mut i32,
) -> i32 {
    let (y, x) = angle.sin_cos();
    let mut column = Column {
        view,
        direction: Vector2 { x, y },
        cosine: (angle - view.angle).cos(),
        phase,
        bottom: (view.view.y + view.view.height) as i32,
        // C supplies one writable slot per row. Only the returned prefix is read.
        spans: unsafe { std::slice::from_raw_parts_mut(spans, view.view.height as usize) },
        count: 0,
    };
    // C supplies matching arrays. The closest sprite is last, so the ray
    // can process every sprite once as it crosses the terrain front to back.
    let sprites = if sprite_count > 0 {
        unsafe { std::slice::from_raw_parts(sprites, sprite_count as usize) }
    } else {
        &[]
    };
    let mut remaining = sprites.len();
    let layers = crate::raycaster::trace(map, view.origin, angle, |level, enter, exit| {
        while remaining > 0 {
            let depth = sprites[remaining - 1].depth;
            if depth > exit * column.cosine {
                break;
            }
            remaining -= 1;
            // Keep the silhouette of nearer steps and stop the current tread
            // exactly at the billboard. Farther terrain cannot cover it.
            let row = column.bottom.min(view.row(height(level), depth) as i32);
            unsafe { clip_rows.add(remaining).write(row) };
        }
        column.visit(level, enter, exit);
    });
    // Any remaining sprites lie behind the first wall.
    for index in 0..remaining {
        unsafe { clip_rows.add(index).write(view.view.y as i32) };
    }
    if let Some(distance) = layers.nearest_distance() {
        // Close the lip between a recessed puddle and the nearest wall base.
        column.visit(0, distance, distance);
    }
    walls.write(layers);
    column.count as i32
}
