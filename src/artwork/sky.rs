mod clouds;
mod julia;
mod oil;
mod ripples;
mod shared;

use crate::{
    Color,
    projection::Projection,
    signals::Signals,
    sky::{Sky, SkyStyle},
};

// Choose Ripples, Oil, Julia, Clouds, or Custom.
pub(crate) const SKY: SkyStyle = SkyStyle::Oil;

// Custom sky example. UV runs left to right and from the top to the horizon.
pub(crate) fn color(u: f32, v: f32, signals: Signals) -> Color {
    let x = u - 0.5;
    let y = v - 0.45;
    let radius = x.hypot(y);
    let wave = (40.0 * radius - 2.0 * signals.time as f32 - 0.015 * signals.distance as f32).sin();
    let light = (wave.max(0.0).powi(5) * signals.pulse * 220.0) as u8;
    Color::rgb([light / 3, light / 2, light])
}

// Prepare the selected effect once per frame.
pub(crate) fn sampler(sky: Sky, view: Projection) -> impl Fn(f32, f32) -> Color {
    let ripples = (sky.mode == SkyStyle::Ripples as u32)
        .then(|| ripples::Ripples::new(sky.signals.seed, sky.signals.time, view));
    let oil = (sky.mode == SkyStyle::Oil as u32).then(|| oil::OilSky::new(sky.signals, view));
    move |u, v| {
        if let Some(scene) = &oil {
            scene.color(u, v)
        } else if let Some(scene) = &ripples {
            scene.color(u, v)
        } else if sky.mode == SkyStyle::Julia as u32 {
            julia::color(sky, u, v)
        } else if sky.mode == SkyStyle::Custom as u32 {
            color(u, v, sky.signals)
        } else {
            clouds::color(sky, u, v)
        }
    }
}
