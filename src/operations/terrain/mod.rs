pub(crate) mod texture;

use crate::terrain_tuning::*;

use crate::{Color, Map, TILE_SIZE, Vector2, projection::Projection, signals::advance_phase};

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

#[unsafe(export_name = "AdvanceWater")]
pub extern "C" fn advance_water(phase: f32, dt: f32) -> f32 {
    advance_phase(phase, RIPPLE_HZ, dt)
}

#[unsafe(export_name = "GroundColor")]
pub extern "C" fn ground_color(level: i32) -> Color {
    match level {
        -1 => Color::rgb(WATER_LIGHT),
        1..=8 => {
            let channel = |i: usize| {
                (STEP_BASE_COLOR[i] as u16 + STEP_COLOR_INCREMENT[i] as u16 * level as u16).min(255)
                    as u8
            };
            Color::rgb([channel(0), channel(1), channel(2)])
        }
        _ => Color::rgb(FLAT_COLOR),
    }
}

// Sample ripples in world space so they stay in place as the player turns.
fn water(x: f32, y: f32, phase: f32) -> Color {
    let wave = (y * WATER_PRIMARY_Y_FREQUENCY
        + WATER_BEND_STRENGTH * (x * WATER_BEND_FREQUENCY + phase).sin()
        - phase)
        .sin()
        + (x * WATER_SECONDARY_X_FREQUENCY - y * WATER_SECONDARY_Y_FREQUENCY + phase).cos();
    if wave > WATER_FOAM_THRESHOLD {
        Color::rgb(WATER_FOAM)
    } else if wave > WATER_LIGHT_THRESHOLD {
        Color::rgb(WATER_LIGHT)
    } else if wave > WATER_MID_THRESHOLD {
        Color::rgb(WATER_MID)
    } else {
        Color::rgb(WATER_DARK)
    }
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
    let layers = crate::raycaster::trace(map, view.origin, angle, |level, enter, exit| {
        column.visit(level, enter, exit);
    });
    if let Some(distance) = layers.nearest_distance() {
        // Close the lip between a recessed puddle and the nearest wall base.
        column.visit(0, distance, distance);
    }
    walls.write(layers);
    column.count as i32
}
