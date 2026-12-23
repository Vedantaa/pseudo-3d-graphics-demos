use std::f32::consts::TAU;

// Matches Signals in signals.h.
#[repr(C)]
#[derive(Clone, Copy)]
pub(crate) struct Signals {
    pub time: f64,
    pub distance: f64,
    pub speed: f32,
    pub heading: f32,
    pub height: f32,
    pub vertical_speed: f32,
    pub pulse: f32,
    pub seed: u32,
}

// Integrate frequency in Hz so speed changes keep the phase continuous.
#[unsafe(export_name = "AdvancePhase")]
pub extern "C" fn advance_phase(phase: f32, hz: f32, dt: f32) -> f32 {
    (phase + TAU * hz * dt) % TAU
}

#[unsafe(export_name = "Pulse")]
pub extern "C" fn pulse(phase: f32, depth: f32) -> f32 {
    1.0 - depth * (0.5 - 0.5 * phase.cos())
}
