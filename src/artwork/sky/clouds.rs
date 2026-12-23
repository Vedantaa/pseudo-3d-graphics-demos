use crate::{Color, sky::Sky};
use std::f32::consts::TAU;

const SKY_CELLS: i32 = 16;
const VIEW_CELLS: f32 = 6.0;
const WIND: f32 = 0.18;
const CONTRAST: f32 = 0.78;
const COOL_TINT: f32 = 0.035;

const BAND_SPACING: f32 = 2.5;
const BANK_VERTICAL_WIND: f32 = 0.31;
const BILLOW_VERTICAL_SCALE: f32 = 2.3;
const BILLOW_HORIZONTAL_WIND: f32 = 1.37;
const BILLOW_VERTICAL_WIND: f32 = -0.5;
const BILLOW_OFFSET: f32 = 19.0;
const WISP_VERTICAL_SCALE: f32 = 6.1;
const WISP_HORIZONTAL_WIND: f32 = 3.2;
const WISP_OFFSET: f32 = 43.0;
const BANK_WEIGHT: f32 = 0.59;
const BILLOW_WEIGHT: f32 = 0.29;
const WISP_WEIGHT: f32 = 0.12;
const HORIZON_GLOW: f32 = 0.32;
const PHASE_GLOW: f32 = 0.08;
const BILLOW_HORIZONTAL_SCALE: i32 = 2;
const WISP_HORIZONTAL_SCALE: i32 = 5;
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
pub(super) fn color(sky: Sky, u: f32, v: f32) -> Color {
    let x = sky.signals.heading / TAU * SKY_CELLS as f32 + (u - 0.5) * VIEW_CELLS;
    let y = v * sky.bands * BAND_SPACING;
    let t = sky.drift * WIND;
    let bank = clouds(
        sky.signals.seed,
        x - t,
        y + BANK_VERTICAL_WIND * t,
        SKY_CELLS,
    );
    let billows = clouds(
        sky.signals.seed,
        BILLOW_HORIZONTAL_SCALE as f32 * x - BILLOW_HORIZONTAL_WIND * t,
        BILLOW_VERTICAL_SCALE * y + BILLOW_VERTICAL_WIND * t + BILLOW_OFFSET,
        SKY_CELLS * BILLOW_HORIZONTAL_SCALE,
    );
    let wisps = clouds(
        sky.signals.seed,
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
