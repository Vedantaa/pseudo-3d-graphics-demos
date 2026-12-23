// Fixed elevation above the level's zero-height floor, in tiles.
pub(crate) const PLANE_HEIGHT_TILES: f32 = 6.0;
pub(crate) const IMPACT_CELL_TILES: f32 = 2.6;

// Fade distant rings before they become thinner than the sky texture can show.
pub(crate) const FADE_START_TILES: f32 = 5.0;
pub(crate) const FADE_END_TILES: f32 = 12.0;

// Seconds. Each cell spawns one impact per interval, with staggered starts.
pub(crate) const BURST_INTERVAL: f64 = 4.3;
pub(crate) const LIFETIME: f32 = 2.8;
pub(crate) const EXPANSION_SPEED: f32 = 1.25; // tiles per second
pub(crate) const RING_SPACING: f32 = 0.31; // tiles
pub(crate) const TRAIL_WIDTH: f32 = 0.95;
pub(crate) const FRONT_WIDTH: f32 = 0.115;

// The impact scatters bright pixels before the rings spread.
pub(crate) const FLASH_DURATION: f32 = 0.30;
pub(crate) const FLASH_RADIUS: f32 = 0.43; // tiles
pub(crate) const FLASH_STRENGTH: f32 = 2.1;
pub(crate) const GRAIN: f32 = 0.48;
pub(crate) const GRAIN_CELLS: f32 = 48.0; // speckles per tile

// Anything below the first threshold is black.
pub(crate) const THRESHOLDS: [f32; 4] = [0.075, 0.18, 0.34, 0.64];
pub(crate) const PALETTE: [u8; 5] = [0, 40, 102, 189, 255];
