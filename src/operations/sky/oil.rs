use super::ripples::{Ripples, WaterPoint};
use crate::{
    Color, TILE_SIZE,
    noise::{smoothstep, value_noise},
    oil_tuning::*,
    projection::Projection,
    ripple_tuning::PLANE_HEIGHT_TILES,
};

pub(super) struct OilSky {
    surface: Ripples,
    seed: u32,
    drift: [f32; 2],
    eye_x: f32,
    eye_y: f32,
    rise: f32,
}

impl OilSky {
    pub(super) fn new(seed: u32, time: f64, view: Projection) -> Self {
        Self {
            surface: Ripples::new(seed, time, view),
            seed,
            drift: DRIFT.map(|rate| (time * f64::from(rate)) as f32),
            eye_x: view.origin.x / TILE_SIZE,
            eye_y: view.origin.y / TILE_SIZE,
            rise: PLANE_HEIGHT_TILES - view.eye() / TILE_SIZE,
        }
    }

    pub(super) fn color(&self, u: f32, v: f32) -> Color {
        let Some(WaterPoint { x, y, fade }) = self.surface.point(u, v) else {
            return Color::rgb([0; 3]);
        };

        // Curl the outline of each pool with a pair of low-frequency noise fields.
        let drift_x = x + self.drift[0];
        let drift_y = y + self.drift[1];
        let warp = |salt| {
            (value_noise(self.seed ^ salt, drift_x * WARP_SCALE, drift_y * WARP_SCALE) - 0.5)
                * WARP_STRENGTH
        };
        let oil_x = drift_x + warp(0xb529_7a4d);
        let oil_y = drift_y + warp(0x68e3_1da4);
        let noise = |salt, scale| value_noise(self.seed ^ salt, oil_x * scale, oil_y * scale);
        let detail = noise(0x1b56_c4e9, DETAIL_SCALE);
        let patch =
            noise(0x9e37_79b9, PATCH_SCALE) * (1.0 - DETAIL_WEIGHT) + detail * DETAIL_WEIGHT;
        let coverage = smoothstep(COVERAGE[0], COVERAGE[1], patch);
        if coverage <= 0.0 {
            return Color::rgb([0; 3]);
        }

        // Tilt the surface normal with the same radial waves as the ripple sky.
        let field = self.surface.waves(x, y, true);
        let normal_x = -WAVE_HEIGHT * field.slope_x;
        let normal_y = -WAVE_HEIGHT * field.slope_y;
        let view_x = x - self.eye_x;
        let view_y = y - self.eye_y;
        let normal_length = (1.0 + normal_x * normal_x + normal_y * normal_y).sqrt();
        let view_length = (self.rise * self.rise + view_x * view_x + view_y * view_y).sqrt();
        let incidence = ((normal_x * view_x + normal_y * view_y + self.rise)
            / (normal_length * view_length))
            .abs()
            .min(1.0);
        // Snell's law gives the angle inside the film. The interference phase
        // depends on thickness times the cosine of that angle.
        let refraction = (1.0 - (1.0 - incidence * incidence) / REFRACTIVE_INDEX.powi(2)).sqrt();
        let thickness = BASE_THICKNESS + THICKNESS_RANGE * noise(0xd1b5_4a35, THICKNESS_SCALE);
        let phase = (thickness * refraction).fract();
        let streak_phase = (phase * STREAKS_PER_CYCLE as f32).fract();
        let streak = 1.0 - smoothstep(0.0, STREAK_WIDTH, (streak_phase - 0.5).abs());
        let light = fade
            * coverage
            * (SURFACE_LIGHT + STREAK_LIGHT * streak + RING_HIGHLIGHT * field.height.abs());
        Color::rgb(palette(phase, light))
    }
}

fn palette(phase: f32, light: f32) -> [u8; 3] {
    let position = phase * PALETTE.len() as f32;
    let index = position as usize % PALETTE.len();
    let first = PALETTE[index];
    let next = PALETTE[(index + 1) % PALETTE.len()];
    std::array::from_fn(|i| {
        let channel = first[i] as f32 + (next[i] as f32 - first[i] as f32) * position.fract();
        (channel * light) as u8
    })
}
