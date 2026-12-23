pub(crate) fn grid_seed(seed: u32, x: i32, y: i32) -> u32 {
    seed ^ (x as u32).wrapping_mul(0x9e37_79b9) ^ (y as u32).wrapping_mul(0x85eb_ca6b)
}

pub(crate) fn unit_noise(mut bits: u32) -> f32 {
    bits ^= bits >> 16;
    bits = bits.wrapping_mul(0x7feb_352d);
    bits ^= bits >> 15;
    bits = bits.wrapping_mul(0x846c_a68b);
    bits ^= bits >> 16;
    (bits >> 8) as f32 * (1.0 / 16_777_216.0)
}

pub(crate) fn smoothstep(low: f32, high: f32, value: f32) -> f32 {
    let fraction = ((value - low) / (high - low)).clamp(0.0, 1.0);
    fraction * fraction * (3.0 - 2.0 * fraction)
}

pub(crate) fn value_noise(seed: u32, x: f32, y: f32) -> f32 {
    let ix = x.floor() as i32;
    let iy = y.floor() as i32;
    let u = smoothstep(0.0, 1.0, x - x.floor());
    let v = smoothstep(0.0, 1.0, y - y.floor());
    let row = |j| {
        let left = unit_noise(grid_seed(seed, ix, j));
        let right = unit_noise(grid_seed(seed, ix + 1, j));
        left + (right - left) * u
    };
    let top = row(iy);
    top + (row(iy + 1) - top) * v
}
