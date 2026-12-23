use crate::TILE_SIZE;

use crate::terrain_tuning::*;

#[repr(C)]
pub struct GroundParameters {
    pub(crate) scale: f32,
    pub(crate) contrast: f32,
    pub(crate) speed: f32,
    pub(crate) response: f32,
}

#[unsafe(export_name = "GroundDefaults")]
pub extern "C" fn defaults() -> GroundParameters {
    GroundParameters {
        scale: DEFAULT_SCALE,
        contrast: DEFAULT_CONTRAST,
        speed: DEFAULT_SPEED,
        response: DEFAULT_RESPONSE,
    }
}

// Input directions are -1, 0 or 1. Keep tuning independent of the keyboard.
#[unsafe(export_name = "AdjustGround")]
pub extern "C" fn adjust(
    mut ground: GroundParameters,
    scale: f32,
    contrast: f32,
    speed: f32,
    response: f32,
    dt: f32,
) -> GroundParameters {
    ground.scale = (ground.scale + scale * dt * SCALE_RATE).clamp(SCALE_RANGE.0, SCALE_RANGE.1);
    ground.contrast =
        (ground.contrast + contrast * dt * CONTRAST_RATE).clamp(CONTRAST_RANGE.0, CONTRAST_RANGE.1);
    ground.speed = (ground.speed + speed * dt * SPEED_RATE).clamp(SPEED_RANGE.0, SPEED_RANGE.1);
    ground.response =
        (ground.response + response * dt * RESPONSE_RATE).clamp(RESPONSE_RANGE.0, RESPONSE_RANGE.1);
    ground
}

#[unsafe(export_name = "AdvanceGroundDrift")]
pub extern "C" fn advance(drift: f32, ground: GroundParameters, dt: f32, distance: f32) -> f32 {
    if dt <= 0.0 {
        return drift;
    }
    drift + ground.speed * dt + ground.response * distance / TILE_SIZE
}
