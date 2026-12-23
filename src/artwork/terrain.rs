use crate::{Color, signals::advance_phase};

const RIPPLE_HZ: f32 = 0.55;

const WATER_BEND_FREQUENCY: f32 = 0.13;
const WATER_BEND_STRENGTH: f32 = 1.8;
const WATER_PRIMARY_Y_FREQUENCY: f32 = 0.48;
const WATER_SECONDARY_X_FREQUENCY: f32 = 0.32;
const WATER_SECONDARY_Y_FREQUENCY: f32 = 0.21;
const WATER_FOAM_THRESHOLD: f32 = 1.65;
const WATER_LIGHT_THRESHOLD: f32 = 0.65;
const WATER_MID_THRESHOLD: f32 = -0.75;
const WATER_FOAM: [u8; 3] = [172, 249, 249];
const WATER_LIGHT: [u8; 3] = [24, 155, 194];
const WATER_MID: [u8; 3] = [23, 106, 158];
const WATER_DARK: [u8; 3] = [36, 65, 124];
pub(crate) const RISER_COLOR: [u8; 3] = [86, 39, 68];
const STEP_BASE_COLOR: [u8; 3] = [164, 92, 96];
const STEP_COLOR_INCREMENT: [u8; 3] = [10, 12, 5];
const FLAT_COLOR: [u8; 3] = [255, 255, 255];

#[unsafe(export_name = "AdvanceWater")]
pub extern "C" fn advance_water(phase: f32, dt: f32) -> f32 {
    advance_phase(phase, RIPPLE_HZ, dt)
}

#[unsafe(export_name = "GroundColor")]
pub extern "C" fn ground_color(level: i32) -> Color {
    match level {
        -1 => Color::rgb(WATER_LIGHT),
        1..=8 => {
            let channel = |i: usize| {
                (STEP_BASE_COLOR[i] as u16 + STEP_COLOR_INCREMENT[i] as u16 * level as u16).min(255)
                    as u8
            };
            Color::rgb([channel(0), channel(1), channel(2)])
        }
        _ => Color::rgb(FLAT_COLOR),
    }
}

// Sample ripples in world space so they stay in place as the player turns.
pub(crate) fn water(x: f32, y: f32, phase: f32) -> Color {
    let wave = (y * WATER_PRIMARY_Y_FREQUENCY
        + WATER_BEND_STRENGTH * (x * WATER_BEND_FREQUENCY + phase).sin()
        - phase)
        .sin()
        + (x * WATER_SECONDARY_X_FREQUENCY - y * WATER_SECONDARY_Y_FREQUENCY + phase).cos();
    if wave > WATER_FOAM_THRESHOLD {
        Color::rgb(WATER_FOAM)
    } else if wave > WATER_LIGHT_THRESHOLD {
        Color::rgb(WATER_LIGHT)
    } else if wave > WATER_MID_THRESHOLD {
        Color::rgb(WATER_MID)
    } else {
        Color::rgb(WATER_DARK)
    }
}
