// Smooth escape count for z <- z² + c. None means the orbit stayed inside
// the escape radius for the entire iteration budget.
pub(crate) fn julia(mut x: f32, mut y: f32, c: [f32; 2], limit: u32) -> Option<f32> {
    let escape_squared = 16.0_f32.max(c[0] * c[0] + c[1] * c[1]);
    for n in 1..=limit {
        (x, y) = (x * x - y * y + c[0], 2.0 * x * y + c[1]);
        let r2 = x * x + y * y;
        if r2 > escape_squared {
            return Some(n as f32 + 1.0 - (0.5 * r2.log2()).log2());
        }
    }
    None
}
