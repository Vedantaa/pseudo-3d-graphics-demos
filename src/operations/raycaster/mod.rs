use crate::artwork::wall::{DEFAULT_SUN_X, DEFAULT_SUN_Y, SUN_RISE, SUN_X, SUN_Y};
use crate::settings::walls::WALL_HEIGHT_TILES;
use crate::{Map, TILE_SIZE, Vector2};

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RayHit {
    position: Vector2,
    distance: f32,
    height: i32,
    u: f32,
}

struct Axis {
    cell: i32,
    step: i32,
    next: f64,
    delta: f64,
}

impl Axis {
    fn new(origin: f32, direction: f32) -> Self {
        let cell = (origin / TILE_SIZE).floor() as i32;
        if direction == 0.0 {
            return Self {
                cell,
                step: 0,
                next: f64::INFINITY,
                delta: f64::INFINITY,
            };
        }
        let step = if direction > 0.0 { 1 } else { -1 };
        let boundary = (cell as f64 + step.max(0) as f64) * TILE_SIZE as f64;
        Self {
            cell,
            step,
            next: (boundary - origin as f64) / direction as f64,
            delta: TILE_SIZE as f64 / (direction as f64).abs(),
        }
    }

    fn cross(&mut self, distance: f64) {
        if self.next == distance {
            self.cell += self.step;
            self.next += self.delta;
        }
    }
}

#[unsafe(export_name = "CastRay")]
pub extern "C" fn cast_ray(map: &Map, origin: Vector2, angle: f32) -> RayHit {
    cast_ray_layers(map, origin, angle).hits[0]
}

// Matches TILE_MAX_HEIGHT in map.h.
const MAX_HEIGHT: usize = 9;

#[repr(C)]
pub struct RayLayers {
    hits: [RayHit; MAX_HEIGHT],
    count: i32,
}

impl RayLayers {
    pub fn nearest_distance(&self) -> Option<f32> {
        (self.count > 0).then(|| self.hits[0].distance)
    }
}

#[unsafe(export_name = "CastRayLayers")]
pub extern "C" fn cast_ray_layers(map: &Map, origin: Vector2, angle: f32) -> RayLayers {
    trace(map, origin, angle, |_, _, _| {})
}

// Visit open cells up to the nearest wall, then continue for taller roofs.
pub fn trace(
    map: &Map,
    origin: Vector2,
    angle: f32,
    mut ground: impl FnMut(i8, f32, f32),
) -> RayLayers {
    let mut layers = RayLayers {
        hits: [RayHit {
            position: origin,
            distance: 0.0,
            height: 0,
            u: 0.0,
        }; MAX_HEIGHT],
        count: 0,
    };
    let mut tallest = 0;
    let (dy, dx) = angle.sin_cos();
    let mut x = Axis::new(origin.x, dx);
    let mut y = Axis::new(origin.y, dy);
    let mut distance = 0.0;
    let mut crossed_x = false;
    loop {
        let outside = x.cell < 0 || x.cell >= map.width || y.cell < 0 || y.cell >= map.height;
        let height = if outside {
            1
        } else {
            map.tiles[y.cell as usize][x.cell as usize]
        };
        if tallest == 0 && height == 0 {
            let level = map.ground[y.cell as usize][x.cell as usize];
            ground(level, distance as f32, x.next.min(y.next) as f32);
        }
        // A farther wall of equal or lesser height is always hidden.
        if height > tallest {
            let i = layers.count as usize;
            let position = Vector2 {
                x: (origin.x as f64 + dx as f64 * distance) as f32,
                y: (origin.y as f64 + dy as f64 * distance) as f32,
            };
            // Follow the face from left to right as seen by the player.
            let along = if crossed_x {
                position.y * dx.signum()
            } else {
                -position.x * dy.signum()
            };
            layers.hits[i] = RayHit {
                u: (along / TILE_SIZE).rem_euclid(1.0),
                position,
                distance: distance as f32,
                height,
            };
            layers.count += 1;
            tallest = height;
        }
        if outside || tallest >= MAX_HEIGHT as i32 {
            break;
        }
        distance = x.next.min(y.next);
        if !distance.is_finite() {
            break;
        }
        // At a corner both axes cross at the same distance.
        crossed_x = x.next == distance;
        x.cross(distance);
        y.cross(distance);
    }
    layers
}

// Sun toward map northwest. For each tile toward the sun, project its
// roof down to the receiving wall. Return the highest shadow in tile widths.
#[unsafe(export_name = "WallHeightTiles")]
pub extern "C" fn wall_height_tiles() -> f32 {
    WALL_HEIGHT_TILES
}

#[unsafe(export_name = "WallShadowHeight")]
pub extern "C" fn wall_shadow_height(map: &Map, position: Vector2) -> f32 {
    let length = SUN_X.hypot(SUN_Y);
    let (sun_x, sun_y) = if length > 0.0 {
        (SUN_X / length, SUN_Y / length)
    } else {
        (DEFAULT_SUN_X, DEFAULT_SUN_Y)
    };
    let mut x = Axis::new(position.x, sun_x);
    let mut y = Axis::new(position.y, sun_y);
    // Start on the sunward side of a grid line, including outer map edges.
    x.cross(0.0);
    y.cross(0.0);
    let mut distance = 0.0;
    let mut shadow = 0.0_f32;
    while x.cell >= 0 && x.cell < map.width && y.cell >= 0 && y.cell < map.height {
        let roof = map.tiles[y.cell as usize][x.cell as usize] as f32 * WALL_HEIGHT_TILES;
        shadow = shadow.max(roof - distance * SUN_RISE);
        let next = x.next.min(y.next);
        distance = next as f32 / TILE_SIZE;
        if MAX_HEIGHT as f32 * WALL_HEIGHT_TILES - distance * SUN_RISE <= shadow {
            break;
        }
        x.cross(next);
        y.cross(next);
    }
    shadow
}
