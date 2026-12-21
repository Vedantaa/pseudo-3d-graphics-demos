use crate::TILE_SIZE;

#[repr(C)]
pub struct GroundParameters {
    scale: f32,
    contrast: f32,
    speed: f32,
    response: f32,
}

#[unsafe(export_name = "GroundDefaults")]
pub extern "C" fn defaults() -> GroundParameters {
    GroundParameters {
        scale: 2.4,
        contrast: 1.0,
        speed: 0.32,
        response: 0.42,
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
    ground.scale = (ground.scale + scale * dt * 2.0).clamp(0.25, 12.0);
    ground.contrast = (ground.contrast + contrast * dt * 0.5).clamp(0.0, 2.0);
    ground.speed = (ground.speed + speed * dt * 0.5).clamp(0.0, 3.0);
    ground.response = (ground.response + response * dt * 0.5).clamp(0.0, 3.0);
    ground
}

#[unsafe(export_name = "AdvanceGroundDrift")]
pub extern "C" fn advance(drift: f32, ground: GroundParameters, dt: f32, distance: f32) -> f32 {
    if dt <= 0.0 {
        return drift;
    }
    drift + ground.speed * dt + ground.response * distance / TILE_SIZE
}
