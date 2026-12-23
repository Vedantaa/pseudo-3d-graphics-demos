pub(crate) const DEFAULT_SCALE: f32 = 2.4;
pub(crate) const DEFAULT_CONTRAST: f32 = 1.0;
pub(crate) const DEFAULT_SPEED: f32 = 0.32;
pub(crate) const DEFAULT_RESPONSE: f32 = 0.42;

pub(crate) const SCALE_RATE: f32 = 2.0;
pub(crate) const SCALE_RANGE: (f32, f32) = (0.25, 12.0);
pub(crate) const CONTRAST_RATE: f32 = 0.5;
pub(crate) const CONTRAST_RANGE: (f32, f32) = (0.0, 2.0);
pub(crate) const SPEED_RATE: f32 = 0.5;
pub(crate) const SPEED_RANGE: (f32, f32) = (0.0, 3.0);
pub(crate) const RESPONSE_RATE: f32 = 0.5;
pub(crate) const RESPONSE_RANGE: (f32, f32) = (0.0, 3.0);

// World units. The highest landing stays below the eye even from a puddle.
pub(crate) const STEP: f32 = 10.0;
pub(crate) const PUDDLE_DEPTH: f32 = 8.0;
pub(crate) const CAMERA_SPEED: f32 = 100.0;
pub(crate) const RIPPLE_HZ: f32 = 0.55;

pub(crate) const WATER_BEND_FREQUENCY: f32 = 0.13;
pub(crate) const WATER_BEND_STRENGTH: f32 = 1.8;
pub(crate) const WATER_PRIMARY_Y_FREQUENCY: f32 = 0.48;
pub(crate) const WATER_SECONDARY_X_FREQUENCY: f32 = 0.32;
pub(crate) const WATER_SECONDARY_Y_FREQUENCY: f32 = 0.21;
pub(crate) const WATER_FOAM_THRESHOLD: f32 = 1.65;
pub(crate) const WATER_LIGHT_THRESHOLD: f32 = 0.65;
pub(crate) const WATER_MID_THRESHOLD: f32 = -0.75;
pub(crate) const WATER_FOAM: [u8; 3] = [172, 249, 249];
pub(crate) const WATER_LIGHT: [u8; 3] = [24, 155, 194];
pub(crate) const WATER_MID: [u8; 3] = [23, 106, 158];
pub(crate) const WATER_DARK: [u8; 3] = [36, 65, 124];
pub(crate) const RISER_COLOR: [u8; 3] = [86, 39, 68];
pub(crate) const STEP_BASE_COLOR: [u8; 3] = [164, 92, 96];
pub(crate) const STEP_COLOR_INCREMENT: [u8; 3] = [10, 12, 5];
pub(crate) const FLAT_COLOR: [u8; 3] = [255, 255, 255];
