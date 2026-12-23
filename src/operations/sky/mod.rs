mod oil;
mod ripples;

use crate::{Color, TILE_SIZE, projection::Projection};
use std::f32::consts::TAU;

use crate::sky_tuning::*;

#[repr(C)]
pub struct SkyParameters {
    pub(crate) color_hz: f32,
    pub(crate) pulse_hz: f32,
    pub(crate) bands: f32,
    pub(crate) amplitude: f32,
    pub(crate) pulse_depth: f32,
    pub(crate) phase_offset: f32,
}

#[unsafe(export_name = "SkyDefaults")]
pub extern "C" fn sky_defaults() -> SkyParameters {
    SkyParameters {
        color_hz: DEFAULT_COLOR_HZ,
        pulse_hz: DEFAULT_PULSE_HZ,
        bands: DEFAULT_BANDS,
        amplitude: DEFAULT_AMPLITUDE,
        pulse_depth: DEFAULT_PULSE_DEPTH,
        phase_offset: DEFAULT_PHASE_OFFSET,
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
    sky.color_hz = (sky.color_hz + directions.color_hz * COLOR_HZ_RATE * dt)
        .clamp(COLOR_HZ_RANGE.0, COLOR_HZ_RANGE.1);
    sky.bands =
        (sky.bands + directions.bands * BANDS_RATE * dt).clamp(BANDS_RANGE.0, BANDS_RANGE.1);
    sky.amplitude = (sky.amplitude + directions.amplitude * AMPLITUDE_RATE * dt)
        .clamp(AMPLITUDE_RANGE.0, AMPLITUDE_RANGE.1);
    sky.phase_offset = (sky.phase_offset + directions.phase_offset * PHASE_RATE * dt)
        .clamp(PHASE_RANGE.0, PHASE_RANGE.1);
    sky.pulse_hz = (sky.pulse_hz + directions.pulse_hz * PULSE_HZ_RATE * dt)
        .clamp(PULSE_HZ_RANGE.0, PULSE_HZ_RANGE.1);
    sky.pulse_depth = (sky.pulse_depth + directions.pulse_depth * PULSE_DEPTH_RATE * dt)
        .clamp(PULSE_DEPTH_RANGE.0, PULSE_DEPTH_RANGE.1);
    sky
}

#[unsafe(export_name = "AdvanceSkyDrift")]
pub extern "C" fn advance_sky_drift(drift: f32, color_hz: f32, dt: f32, distance: f32) -> f32 {
    if dt <= 0.0 {
        return drift;
    }
    drift + color_hz * dt * DRIFT_PER_CYCLE + DRIFT_PER_TILE * distance / TILE_SIZE
}

// Mode values match SkyMode in sky.h.
const JULIA: u32 = 0;
const RIPPLES: u32 = 2;
const OIL: u32 = 3;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Sky {
    phase: f32,
    bands: f32,
    amplitude: f32,
    gain: f32,
    drift: f32,
    heading: f32,
    seed: u32,
    mode: u32,
    ripple_time: f64,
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

fn sampler(sky: Sky, view: Projection) -> impl Fn(f32, f32) -> Color {
    let ripples =
        (sky.mode == RIPPLES).then(|| ripples::Ripples::new(sky.seed, sky.ripple_time, view));
    let oil = (sky.mode == OIL).then(|| oil::OilSky::new(sky.seed, sky.ripple_time, view));
    move |u, v| {
        if let Some(scene) = &oil {
            scene.color(u, v)
        } else if let Some(scene) = &ripples {
            scene.color(u, v)
        } else if sky.mode == JULIA {
            julia_color(sky, u, v)
        } else {
            cloud_color(sky, u, v)
        }
    }
}

#[unsafe(export_name = "SkyColor")]
pub extern "C" fn sky_color(sky: Sky, view: Projection, u: f32, v: f32) -> Color {
    sampler(sky, view)(u, v)
}

#[unsafe(export_name = "PaintSky")]
pub extern "C" fn paint_sky(
    sky: Sky,
    view: Projection,
    pixels: *mut Color,
    width: i32,
    height: i32,
) {
    if pixels.is_null() || width <= 0 || height <= 0 {
        return;
    }
    let sample = sampler(sky, view);
    let len = width as usize * height as usize;
    // The caller supplies one writable Color per texel. The pixels may be
    // uninitialized, so write through the pointer instead of borrowing them.
    for index in 0..len {
        let x = (index % width as usize) as f32 + 0.5;
        let y = (index / width as usize) as f32 + 0.5;
        unsafe {
            pixels
                .add(index)
                .write(sample(x / width as f32, y / height as f32))
        };
    }
}

// Overlapping layers with different winds continually change the silhouette.
fn cloud_color(sky: Sky, u: f32, v: f32) -> Color {
    let x = sky.heading / TAU * SKY_CELLS as f32 + (u - 0.5) * VIEW_CELLS;
    let y = v * sky.bands * BAND_SPACING;
    let t = sky.drift * WIND;
    let bank = clouds(sky.seed, x - t, y + BANK_VERTICAL_WIND * t, SKY_CELLS);
    let billows = clouds(
        sky.seed,
        BILLOW_HORIZONTAL_SCALE as f32 * x - BILLOW_HORIZONTAL_WIND * t,
        BILLOW_VERTICAL_SCALE * y + BILLOW_VERTICAL_WIND * t + BILLOW_OFFSET,
        SKY_CELLS * BILLOW_HORIZONTAL_SCALE,
    );
    let wisps = clouds(
        sky.seed,
        WISP_HORIZONTAL_SCALE as f32 * x - WISP_HORIZONTAL_WIND * t,
        WISP_VERTICAL_SCALE * y + bank + WISP_OFFSET,
        SKY_CELLS * WISP_HORIZONTAL_SCALE,
    );
    let density = BANK_WEIGHT * bank + BILLOW_WEIGHT * billows + WISP_WEIGHT * wisps;
    let glow = (sky.phase + TAU * v * sky.bands + bank).sin();
    let tone = sky.gain
        * (1.0 + sky.amplitude * (HORIZON_GLOW * v + CONTRAST * density + PHASE_GLOW * glow));
    let tint = sky.gain * sky.amplitude * COOL_TINT;
    Color {
        r: (tone - tint) as u8,
        g: tone as u8,
        b: (tone + tint) as u8,
        a: 255,
    }
}

fn julia_color(sky: Sky, u: f32, v: f32) -> Color {
    use crate::fractal_tuning::*;

    // Mirror adjacent views to join the panorama without a seam on a full turn.
    let azimuth = u + 4.0 * (sky.heading / TAU).rem_euclid(1.0);
    let horizontal = 0.5 - (azimuth.rem_euclid(2.0) - 1.0).abs();
    let zoom = (ZOOM * (1.0 + ZOOM_DEPTH * (sky.drift * ZOOM_RATE).sin())).max(0.001);
    let x = CENTER[0] + horizontal * 3.2 / zoom;
    let y = CENTER[1] + (v - 0.5) * 1.5 / zoom;
    let (sin, cos) = sky.phase.sin_cos();
    let c = [C_REAL + MORPH_RADIUS * cos, C_IMAG + MORPH_RADIUS * sin];
    let escape = crate::fractal::julia(x, y, c, ITERATIONS);
    let rgb = match escape {
        None => INTERIOR,
        Some(count) => {
            let t = (count * COLOR_DENSITY * sky.bands).rem_euclid(1.0) * PALETTE.len() as f32;
            let index = t as usize % PALETTE.len();
            let a = PALETTE[index];
            let b = PALETTE[(index + 1) % PALETTE.len()];
            std::array::from_fn(|i| (a[i] as f32 + (b[i] as f32 - a[i] as f32) * t.fract()) as u8)
        }
    };
    Color::rgb(rgb.map(|channel| {
        (sky.gain * (1.0 + sky.amplitude * (2.0 * channel as f32 / 255.0 - 1.0))) as u8
    }))
}
