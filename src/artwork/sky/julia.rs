use crate::{Color, sky::Sky};
use std::f32::consts::TAU;

// Julia set: c traces a small circle around this complex point.
const C_REAL: f32 = -0.812;
const C_IMAG: f32 = 0.156;
const MORPH_RADIUS: f32 = 0.012;
const ITERATIONS: u32 = 72;

// Complex plane coordinates. Larger zoom shows a smaller region.
const CENTER: [f32; 2] = [-0.12, -0.025];
const ZOOM: f32 = 1.15;
const ZOOM_DEPTH: f32 = 0.15;
const ZOOM_RATE: f32 = 0.24; // radians per unit of sky drift

// RGB from fast escape through the spiral edges. The last stop wraps to the first.
const PALETTE: [[u8; 3]; 6] = [
    [10, 9, 40],
    [53, 26, 113],
    [196, 58, 135],
    [255, 169, 109],
    [144, 246, 232],
    [27, 96, 158],
];
const INTERIOR: [u8; 3] = [8, 6, 27];
const COLOR_DENSITY: f32 = 0.026; // palette cycles per iteration

pub(super) fn color(sky: Sky, u: f32, v: f32) -> Color {
    // Mirror adjacent views to join the panorama without a seam on a full turn.
    let azimuth = u + 4.0 * (sky.signals.heading / TAU).rem_euclid(1.0);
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
