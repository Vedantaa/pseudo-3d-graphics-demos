pub(crate) const DEFAULT_COLOR_HZ: f32 = 0.1;
pub(crate) const DEFAULT_PULSE_HZ: f32 = 0.06;
pub(crate) const DEFAULT_BANDS: f32 = 1.0;
pub(crate) const DEFAULT_AMPLITUDE: f32 = 0.9;
pub(crate) const DEFAULT_PULSE_DEPTH: f32 = 0.14;
pub(crate) const DEFAULT_PHASE_OFFSET: f32 = 0.0;

// Rates are cells per unit of drift.
pub(crate) const SKY_CELLS: i32 = 16;
pub(crate) const VIEW_CELLS: f32 = 6.0;
pub(crate) const WIND: f32 = 0.18;
pub(crate) const CONTRAST: f32 = 0.78;
pub(crate) const COOL_TINT: f32 = 0.035;

pub(crate) const DRIFT_PER_CYCLE: f32 = 10.0;
pub(crate) const DRIFT_PER_TILE: f32 = 1.0;

pub(crate) const COLOR_HZ_RATE: f32 = 0.1;
pub(crate) const BANDS_RATE: f32 = 1.0;
pub(crate) const AMPLITUDE_RATE: f32 = 0.5;
pub(crate) const PHASE_RATE: f32 = 0.5 * std::f32::consts::TAU;
pub(crate) const PULSE_HZ_RATE: f32 = 0.2;
pub(crate) const PULSE_DEPTH_RATE: f32 = 0.5;
pub(crate) const BAND_SPACING: f32 = 2.5;
pub(crate) const BANK_VERTICAL_WIND: f32 = 0.31;
pub(crate) const BILLOW_VERTICAL_SCALE: f32 = 2.3;
pub(crate) const BILLOW_HORIZONTAL_WIND: f32 = 1.37;
pub(crate) const BILLOW_VERTICAL_WIND: f32 = -0.5;
pub(crate) const BILLOW_OFFSET: f32 = 19.0;
pub(crate) const WISP_VERTICAL_SCALE: f32 = 6.1;
pub(crate) const WISP_HORIZONTAL_WIND: f32 = 3.2;
pub(crate) const WISP_OFFSET: f32 = 43.0;
pub(crate) const BANK_WEIGHT: f32 = 0.59;
pub(crate) const BILLOW_WEIGHT: f32 = 0.29;
pub(crate) const WISP_WEIGHT: f32 = 0.12;
pub(crate) const HORIZON_GLOW: f32 = 0.32;
pub(crate) const PHASE_GLOW: f32 = 0.08;
pub(crate) const BILLOW_HORIZONTAL_SCALE: i32 = 2;
pub(crate) const WISP_HORIZONTAL_SCALE: i32 = 5;
pub(crate) const COLOR_HZ_RANGE: (f32, f32) = (-1.0, 1.0);
pub(crate) const BANDS_RANGE: (f32, f32) = (0.0, 8.0);
pub(crate) const AMPLITUDE_RANGE: (f32, f32) = (0.0, 1.0);
pub(crate) const PHASE_RANGE: (f32, f32) = (0.0, std::f32::consts::TAU);
pub(crate) const PULSE_HZ_RANGE: (f32, f32) = (0.0, 1.0);
pub(crate) const PULSE_DEPTH_RANGE: (f32, f32) = (0.0, 1.0);
