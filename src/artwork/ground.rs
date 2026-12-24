use crate::TILE_SIZE;

// Dry ground scale, contrast, idle drift per second and drift per tile.
const DEFAULT_SCALE: f32 = 1.0;
const DEFAULT_CONTRAST: f32 = 1.0;
const DEFAULT_SPEED: f32 = 0.20;
const DEFAULT_RESPONSE: f32 = 0.035;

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

#[unsafe(export_name = "AdvanceGroundDrift")]
pub extern "C" fn advance(drift: f32, ground: GroundParameters, dt: f32, distance: f32) -> f32 {
    if dt <= 0.0 {
        return drift;
    }
    drift + ground.speed * dt + ground.response * distance / TILE_SIZE
}
