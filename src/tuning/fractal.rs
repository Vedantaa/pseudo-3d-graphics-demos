// Julia set: c traces a small circle around this complex point.
pub(crate) const C_REAL: f32 = -0.812;
pub(crate) const C_IMAG: f32 = 0.156;
pub(crate) const MORPH_RADIUS: f32 = 0.012;
pub(crate) const ITERATIONS: u32 = 72;

// Complex plane coordinates. Larger zoom shows a smaller region.
pub(crate) const CENTER: [f32; 2] = [-0.12, -0.025];
pub(crate) const ZOOM: f32 = 1.15;
pub(crate) const ZOOM_DEPTH: f32 = 0.15;
pub(crate) const ZOOM_RATE: f32 = 0.24; // radians per unit of sky drift

// RGB from fast escape through the spiral edges. The last stop wraps to the first.
pub(crate) const PALETTE: [[u8; 3]; 6] = [
    [10, 9, 40],
    [53, 26, 113],
    [196, 58, 135],
    [255, 169, 109],
    [144, 246, 232],
    [27, 96, 158],
];
pub(crate) const INTERIOR: [u8; 3] = [8, 6, 27];
pub(crate) const COLOR_DENSITY: f32 = 0.026; // palette cycles per iteration
