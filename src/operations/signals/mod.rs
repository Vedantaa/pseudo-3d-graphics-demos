use std::f32::consts::TAU;

// Integrate frequency in Hz so speed changes keep the phase continuous.
#[unsafe(export_name = "AdvancePhase")]
pub extern "C" fn advance_phase(phase: f32, hz: f32, dt: f32) -> f32 {
    (phase + TAU * hz * dt) % TAU
}

#[unsafe(export_name = "Pulse")]
pub extern "C" fn pulse(phase: f32, depth: f32) -> f32 {
    1.0 - depth * (0.5 - 0.5 * phase.cos())
}
