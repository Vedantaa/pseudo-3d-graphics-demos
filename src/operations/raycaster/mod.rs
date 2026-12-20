use crate::{Map, TILE_SIZE, Vector2};

#[repr(C)]
pub struct RayHit {
    position: Vector2,
    distance: f32,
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
    let (dy, dx) = angle.sin_cos();
    let mut x = Axis::new(origin.x, dx);
    let mut y = Axis::new(origin.y, dy);
    let mut distance = 0.0;
    // As in GetTile, the map boundary acts as a wall.
    while x.cell >= 0
        && x.cell < map.width
        && y.cell >= 0
        && y.cell < map.height
        && map.tiles[y.cell as usize][x.cell as usize] == 0
    {
        distance = x.next.min(y.next);
        if !distance.is_finite() {
            break;
        }
        // At a corner both axes cross at the same distance.
        x.cross(distance);
        y.cross(distance);
    }
    RayHit {
        position: Vector2 {
            x: (origin.x as f64 + dx as f64 * distance) as f32,
            y: (origin.y as f64 + dy as f64 * distance) as f32,
        },
        distance: distance as f32,
    }
}
