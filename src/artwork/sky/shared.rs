use crate::{TILE_SIZE, sky::SkyParameters};

// Common sky animation and the pulse available to every artwork.
const DEFAULT_COLOR_HZ: f32 = 0.1;
const DEFAULT_PULSE_HZ: f32 = 0.06;
const DEFAULT_BANDS: f32 = 1.0;
const DEFAULT_AMPLITUDE: f32 = 0.9;
const DEFAULT_PULSE_DEPTH: f32 = 0.14;
const DEFAULT_PHASE_OFFSET: f32 = 0.0;

const DRIFT_PER_CYCLE: f32 = 10.0;
const DRIFT_PER_TILE: f32 = 1.0;

#[unsafe(export_name = "SkyDefaults")]
pub extern "C" fn sky_defaults() -> SkyParameters {
    SkyParameters {
        color_hz: DEFAULT_COLOR_HZ,
        pulse_hz: DEFAULT_PULSE_HZ,
        bands: DEFAULT_BANDS,
        amplitude: DEFAULT_AMPLITUDE,
        pulse_depth: DEFAULT_PULSE_DEPTH,
        phase_offset: DEFAULT_PHASE_OFFSET,
    }
}

#[unsafe(export_name = "AdvanceSkyDrift")]
pub extern "C" fn advance_sky_drift(drift: f32, color_hz: f32, dt: f32, distance: f32) -> f32 {
    if dt <= 0.0 {
        return drift;
    }
    drift + color_hz * dt * DRIFT_PER_CYCLE + DRIFT_PER_TILE * distance / TILE_SIZE
}
