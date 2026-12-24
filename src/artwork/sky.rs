mod oil;
mod surface;

use crate::{Color, projection::Projection, signals::Signals};

pub(crate) fn sampler(signals: Signals, view: Projection) -> impl Fn(f32, f32) -> Color {
    let oil = oil::OilSky::new(signals, view);
    move |u, v| oil.color(u, v)
}
