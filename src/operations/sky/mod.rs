use crate::{Color, TILE_SIZE};
use std::f32::consts::TAU;

// Rates are cells per unit of drift.
const SKY_CELLS: i32 = 16;
const VIEW_CELLS: f32 = 6.0;
const WIND: f32 = 0.18;
const CONTRAST: f32 = 0.78;
const COOL_TINT: f32 = 0.035;

const DRIFT_PER_CYCLE: f32 = 10.0;
const DRIFT_PER_TILE: f32 = 1.0;

#[repr(C)]
pub struct SkyParameters {
    color_hz: f32,
    pulse_hz: f32,
    bands: f32,
    amplitude: f32,
    pulse_depth: f32,
    phase_offset: f32,
}

#[unsafe(export_name = "SkyDefaults")]
pub extern "C" fn sky_defaults() -> SkyParameters {
    SkyParameters {
        color_hz: 0.1,
        pulse_hz: 0.06,
        bands: 1.0,
        amplitude: 0.9,
        pulse_depth: 0.14,
        phase_offset: 0.0,
    }
}

// Each direction is -1, 0 or 1. Rates are per second.
#[unsafe(export_name = "AdjustSky")]
pub extern "C" fn adjust_sky(
    mut sky: SkyParameters,
    directions: SkyParameters,
    dt: f32,
) -> SkyParameters {
    let dt = dt.max(0.0);
    sky.color_hz = (sky.color_hz + directions.color_hz * 0.1 * dt).clamp(-1.0, 1.0);
    sky.bands = (sky.bands + directions.bands * dt).clamp(0.0, 8.0);
    sky.amplitude = (sky.amplitude + directions.amplitude * 0.5 * dt).clamp(0.0, 1.0);
    sky.phase_offset =
        (sky.phase_offset + directions.phase_offset * 0.5 * TAU * dt).clamp(0.0, TAU);
    sky.pulse_hz = (sky.pulse_hz + directions.pulse_hz * 0.2 * dt).clamp(0.0, 1.0);
    sky.pulse_depth = (sky.pulse_depth + directions.pulse_depth * 0.5 * dt).clamp(0.0, 1.0);
    sky
}

#[unsafe(export_name = "AdvanceSkyDrift")]
pub extern "C" fn advance_sky_drift(drift: f32, color_hz: f32, dt: f32, distance: f32) -> f32 {
    if dt <= 0.0 {
        return drift;
    }
    drift + color_hz * dt * DRIFT_PER_CYCLE + DRIFT_PER_TILE * distance / TILE_SIZE
}

#[repr(C)]
pub struct Sky {
    phase: f32,
    bands: f32,
    amplitude: f32,
    gain: f32,
    drift: f32,
    heading: f32,
    seed: u32,
}

// Hash a lattice corner deterministically. Wrap only the azimuth, so a full
// turn returns to the same clouds without making the wind repeat each turn.
fn corner(seed: u32, x: i32, y: i32, period: i32) -> f32 {
    let mut h = seed
        ^ (x.rem_euclid(period) as u32).wrapping_mul(0x9e37_79b9)
        ^ (y as u32).wrapping_mul(0x85eb_ca6b);
    h ^= h >> 16;
    h = h.wrapping_mul(0x7feb_352d);
    h ^= h >> 15;
    h = h.wrapping_mul(0x846c_a68b);
    h ^= h >> 16;
    h as f32 * (2.0 / u32::MAX as f32) - 1.0
}

fn clouds(seed: u32, x: f32, y: f32, period: i32) -> f32 {
    let ix = x.floor() as i32;
    let iy = y.floor() as i32;
    let ease = |t: f32| t * t * (3.0 - 2.0 * t);
    let u = ease(x - x.floor());
    let v = ease(y - y.floor());
    let row = |j| corner(seed, ix, j, period) * (1.0 - u) + corner(seed, ix + 1, j, period) * u;
    row(iy) * (1.0 - v) + row(iy + 1) * v
}

// Overlapping layers with different winds continually change the silhouette.
// Keep the original phase signal as a gentle modulation of the grey tones.
#[unsafe(export_name = "SkyColor")]
pub extern "C" fn sky_color(sky: Sky, u: f32, v: f32) -> Color {
    let x = sky.heading / TAU * SKY_CELLS as f32 + (u - 0.5) * VIEW_CELLS;
    let y = v * sky.bands * 2.5;
    let t = sky.drift * WIND;
    let bank = clouds(sky.seed, x - t, y + 0.31 * t, SKY_CELLS);
    let billows = clouds(
        sky.seed,
        2.0 * x - 1.37 * t,
        2.3 * y - 0.5 * t + 19.0,
        SKY_CELLS * 2,
    );
    let wisps = clouds(
        sky.seed,
        5.0 * x - 3.2 * t,
        6.1 * y + bank + 43.0,
        SKY_CELLS * 5,
    );
    let density = 0.59 * bank + 0.29 * billows + 0.12 * wisps;
    let glow = (sky.phase + TAU * v * sky.bands + bank).sin();
    let tone = sky.gain * (1.0 + sky.amplitude * (0.32 * v + CONTRAST * density + 0.08 * glow));
    let tint = sky.gain * sky.amplitude * COOL_TINT;
    Color {
        r: (tone - tint) as u8,
        g: tone as u8,
        b: (tone + tint) as u8,
        a: 255,
    }
}
