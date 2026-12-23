use crate::{Color, artwork, projection::Projection, signals::Signals};

#[repr(C)]
pub struct SkyParameters {
    pub(crate) color_hz: f32,
    pub(crate) pulse_hz: f32,
    pub(crate) bands: f32,
    pub(crate) amplitude: f32,
    pub(crate) pulse_depth: f32,
    pub(crate) phase_offset: f32,
}

// These discriminants match SkyMode in sky.h. All are available to artwork authors.
#[allow(dead_code)]
#[repr(u32)]
#[derive(Clone, Copy)]
pub(crate) enum SkyStyle {
    Julia,
    Clouds,
    Ripples,
    Oil,
    Custom,
}

#[unsafe(export_name = "ArtworkSkyMode")]
pub extern "C" fn artwork_sky_mode() -> u32 {
    artwork::sky::SKY as u32
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Sky {
    pub(crate) phase: f32,
    pub(crate) bands: f32,
    pub(crate) amplitude: f32,
    pub(crate) gain: f32,
    pub(crate) drift: f32,
    pub(crate) mode: u32,
    pub(crate) signals: Signals,
}

#[unsafe(export_name = "SkyColor")]
pub extern "C" fn sky_color(sky: Sky, view: Projection, u: f32, v: f32) -> Color {
    artwork::sky::sampler(sky, view)(u, v)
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
    let sample = artwork::sky::sampler(sky, view);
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
