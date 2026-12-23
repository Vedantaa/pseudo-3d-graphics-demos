use crate::{
    Color,
    wall_tuning::{ATTENUATION, DARK, LIGHT},
};

#[unsafe(export_name = "CalculateWallColor")]
pub extern "C" fn wall_color(depth: f32) -> Color {
    let brightness = 1.0 / (1.0 + ATTENUATION * depth);
    Color::rgb(std::array::from_fn(|i| {
        let shadow = DARK[i] as f32;
        (shadow + (LIGHT[i] as f32 - shadow) * brightness) as u8
    }))
}
