use crate::{Color, artwork, projection::Projection, signals::Signals};

#[unsafe(export_name = "SkyColor")]
pub extern "C" fn sky_color(signals: Signals, view: Projection, u: f32, v: f32) -> Color {
    artwork::sky::sampler(signals, view)(u, v)
}

#[unsafe(export_name = "PaintSky")]
pub extern "C" fn paint_sky(
    signals: Signals,
    view: Projection,
    pixels: *mut Color,
    width: i32,
    height: i32,
) {
    if pixels.is_null() || width <= 0 || height <= 0 {
        return;
    }
    let sample = artwork::sky::sampler(signals, view);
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
