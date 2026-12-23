// Planar coordinates use tiles. Noise scales use cells per tile.
pub(crate) const DRIFT: [f32; 2] = [0.048, -0.027]; // tiles per second
pub(crate) const WARP_SCALE: f32 = 0.39;
pub(crate) const WARP_STRENGTH: f32 = 1.75; // tiles
pub(crate) const PATCH_SCALE: f32 = 0.58;
pub(crate) const DETAIL_SCALE: f32 = 1.57;
pub(crate) const DETAIL_WEIGHT: f32 = 0.32;
pub(crate) const COVERAGE: [f32; 2] = [0.43, 0.65]; // starts and reaches full coverage

// Thickness is expressed in approximate colour cycles at normal incidence.
pub(crate) const THICKNESS_SCALE: f32 = 0.74; // cells per tile
pub(crate) const BASE_THICKNESS: f32 = 1.0;
pub(crate) const THICKNESS_RANGE: f32 = 3.2;
pub(crate) const REFRACTIVE_INDEX: f32 = 1.43;
pub(crate) const WAVE_HEIGHT: f32 = 0.054; // surface displacement in tiles
pub(crate) const RING_HIGHLIGHT: f32 = 0.30;

// Keep the pools dim and use thin streaks for the strongest colours.
pub(crate) const SURFACE_LIGHT: f32 = 0.28;
pub(crate) const STREAK_LIGHT: f32 = 0.64;
pub(crate) const STREAKS_PER_CYCLE: u32 = 3; // whole streak cycles per palette cycle
pub(crate) const STREAK_WIDTH: f32 = 0.14; // fraction of a palette cycle
pub(crate) const PALETTE: [[u8; 3]; 7] = [
    [74, 35, 136],
    [202, 72, 174],
    [232, 153, 74],
    [197, 200, 105],
    [66, 207, 165],
    [34, 117, 164],
    [43, 58, 121],
];
