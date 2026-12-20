use std::f32::consts::TAU;

#[repr(C)]
pub struct Sky {
    phase: f32,
    bands: f32,
    amplitude: f32,
    gain: f32,
}

#[repr(C)]
pub struct Color {
    r: u8,
    g: u8,
    b: u8,
    a: u8,
}

// v runs from the zenith (0) to the horizon (1).
#[unsafe(export_name = "SkyColor")]
pub extern "C" fn sky_color(sky: Sky, v: f32) -> Color {
    let angle = sky.phase + TAU * v * sky.bands;
    let third = TAU / 3.0;
    let channel = |a: f32| (sky.gain * (1.0 + sky.amplitude * a.sin())) as u8;
    Color {
        r: channel(angle),
        g: channel(angle + third),
        b: channel(angle - third),
        a: 255,
    }
}
