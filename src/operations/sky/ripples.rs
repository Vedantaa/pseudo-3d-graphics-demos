use crate::{
    Color, TILE_SIZE,
    noise::{grid_seed, unit_noise},
    projection::{Projection, UpperPlane},
    ripple_tuning::*,
    waves::RadialWave,
};

struct Burst {
    x: f32,
    y: f32,
    strength: f32,
    flash_radius: f32,
    flash_strength: f32,
    wave: RadialWave,
}

pub(super) struct WaterPoint {
    pub x: f32,
    pub y: f32,
    pub fade: f32,
}

#[derive(Default)]
pub(super) struct WaveField {
    pub height: f32,
    pub slope_x: f32,
    pub slope_y: f32,
    flash: f32,
}

pub(super) struct Ripples {
    plane: Option<UpperPlane>,
    cycle: u64,
    cycle_progress: f64,
    lifetime: f32,
    reach: f32,
    seed: u32,
}

impl Ripples {
    pub(super) fn new(seed: u32, time: f64, view: Projection) -> Self {
        let lifetime = LIFETIME.min(BURST_INTERVAL as f32);
        Self {
            plane: view.upper_plane(PLANE_HEIGHT_TILES * TILE_SIZE),
            cycle: (time / BURST_INTERVAL).floor() as u64,
            cycle_progress: time.rem_euclid(BURST_INTERVAL) / BURST_INTERVAL,
            lifetime,
            reach: (lifetime * EXPANSION_SPEED + FRONT_WIDTH).max(FLASH_RADIUS),
            seed,
        }
    }

    fn burst(&self, cell_x: i32, cell_y: i32) -> Option<Burst> {
        // Seed the schedule by world cell. A burst stays put throughout its life.
        let cell_seed = grid_seed(self.seed, cell_x, cell_y);
        let staggered = self.cycle_progress + f64::from(unit_noise(cell_seed));
        let age = (staggered.fract() * BURST_INTERVAL) as f32;
        if age >= self.lifetime {
            return None;
        }

        let cycle = self.cycle.wrapping_add(staggered.floor() as u64);
        let event = cell_seed ^ (cycle as u32).wrapping_mul(0x27d4_eb2f) ^ (cycle >> 32) as u32;
        let x = (cell_x as f32 + unit_noise(event ^ 0xc2b2_ae35)) * IMPACT_CELL_TILES;
        let y = (cell_y as f32 + unit_noise(event ^ 0x1656_67b1)) * IMPACT_CELL_TILES;
        let flash_progress = (age / FLASH_DURATION).min(1.0);
        let strength = 1.0 - age / self.lifetime;
        Some(Burst {
            x,
            y,
            strength: strength * strength,
            flash_radius: FLASH_RADIUS * flash_progress.sqrt(),
            flash_strength: FLASH_STRENGTH * (1.0 - flash_progress),
            wave: RadialWave {
                radius: age * EXPANSION_SPEED,
                spacing: RING_SPACING,
                trail_width: TRAIL_WIDTH,
                front_width: FRONT_WIDTH,
            },
        })
    }

    pub(super) fn point(&self, u: f32, v: f32) -> Option<WaterPoint> {
        let (point, depth) = self.plane.as_ref()?.point(u, v)?;
        let depth = depth / TILE_SIZE;
        if depth >= FADE_END_TILES {
            return None;
        }
        let fade = ((FADE_END_TILES - depth) / (FADE_END_TILES - FADE_START_TILES)).min(1.0);
        Some(WaterPoint {
            x: point.x / TILE_SIZE,
            y: point.y / TILE_SIZE,
            fade,
        })
    }

    pub(super) fn waves(&self, x: f32, y: f32, with_slope: bool) -> WaveField {
        let mut field = WaveField::default();
        // Visit only cells close enough for a wave to reach this point.
        let min_x = impact_cell(x - self.reach);
        let max_x = impact_cell(x + self.reach);
        let min_y = impact_cell(y - self.reach);
        let max_y = impact_cell(y + self.reach);
        for cell_y in min_y..=max_y {
            for cell_x in min_x..=max_x {
                let Some(burst) = self.burst(cell_x, cell_y) else {
                    continue;
                };
                let dx = x - burst.x;
                let dy = y - burst.y;
                let distance_squared = dx * dx + dy * dy;
                let reach = (burst.wave.radius + burst.wave.front_width).max(burst.flash_radius);
                if distance_squared >= reach * reach {
                    continue;
                }

                let distance = distance_squared.sqrt();
                let (height, slope) = burst.wave.sample(distance, with_slope);
                field.height += burst.strength * height;
                if with_slope && distance > 0.0 {
                    let radial = burst.strength * slope / distance;
                    field.slope_x += radial * dx;
                    field.slope_y += radial * dy;
                }
                if distance < burst.flash_radius {
                    let falloff = 1.0 - distance / burst.flash_radius;
                    field.flash = field.flash.max(burst.flash_strength * falloff);
                }
            }
        }

        field
    }

    pub(super) fn color(&self, u: f32, v: f32) -> Color {
        let Some(WaterPoint { x, y, fade }) = self.point(u, v) else {
            return Color::rgb([0; 3]);
        };
        let field = self.waves(x, y, false);
        // Stable speckles on the plane break up the wave fronts.
        let grain = unit_noise(grid_seed(
            self.seed,
            (x * GRAIN_CELLS).floor() as i32,
            (y * GRAIN_CELLS).floor() as i32,
        ));
        let light = fade * (field.height.abs() * (1.0 - GRAIN * grain) + field.flash * grain);
        let band = THRESHOLDS.partition_point(|threshold| light >= *threshold);
        Color::rgb([PALETTE[band]; 3])
    }
}

fn impact_cell(position: f32) -> i32 {
    (position / IMPACT_CELL_TILES).floor() as i32
}
