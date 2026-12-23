use crate::Color;

pub(crate) const SUN_X: f32 = -0.8;
pub(crate) const SUN_Y: f32 = -0.6;
pub(crate) const SUN_RISE: f32 = 0.8;

pub(crate) const DEFAULT_SUN_X: f32 = -0.8;
pub(crate) const DEFAULT_SUN_Y: f32 = -0.6;
// Depth tint in RGB, attenuation per world unit.
const ATTENUATION: f32 = 0.010;
const LIGHT: [u8; 3] = [102, 191, 255];
const DARK: [u8; 3] = [190, 33, 55];

#[unsafe(export_name = "CalculateWallColor")]
pub extern "C" fn wall_color(depth: f32) -> Color {
    let brightness = 1.0 / (1.0 + ATTENUATION * depth);
    Color::rgb(std::array::from_fn(|i| {
        let shadow = DARK[i] as f32;
        (shadow + (LIGHT[i] as f32 - shadow) * brightness) as u8
    }))
}
