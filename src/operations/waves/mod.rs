// A moving radial wave with a sharp front and a longer train behind it.
pub(crate) struct RadialWave {
    pub radius: f32,
    pub spacing: f32,
    pub trail_width: f32,
    pub front_width: f32,
}

impl RadialWave {
    // Returns height and, when requested, its derivative with respect to distance.
    pub fn sample(&self, distance: f32, with_slope: bool) -> (f32, f32) {
        let offset = distance - self.radius;
        let width = if offset > 0.0 {
            self.front_width
        } else {
            self.trail_width
        };
        let envelope = 1.0 - offset.abs() / width;
        if envelope <= 0.0 {
            return (0.0, 0.0);
        }
        let frequency = std::f32::consts::TAU / self.spacing;
        let phase = std::f32::consts::TAU * offset / self.spacing;
        if with_slope {
            let (sin, cos) = phase.sin_cos();
            let envelope_slope = if offset == 0.0 {
                0.0
            } else {
                -offset.signum() / width
            };
            (
                envelope * cos,
                envelope_slope * cos - envelope * frequency * sin,
            )
        } else {
            (envelope * phase.cos(), 0.0)
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn slope_matches_height_on_both_sides_of_the_crest() {
        let wave = RadialWave {
            radius: 2.0,
            spacing: 0.4,
            trail_width: 0.9,
            front_width: 0.15,
        };
        let delta = 0.0001;
        for distance in [1.71, 2.04] {
            let (height, slope) = wave.sample(distance, true);
            let before = wave.sample(distance - delta, false).0;
            let after = wave.sample(distance + delta, false).0;
            assert!((height - wave.sample(distance, false).0).abs() < 0.0001);
            assert!((slope - (after - before) / (2.0 * delta)).abs() < 0.02);
        }
        assert_eq!(wave.sample(2.2, true), (0.0, 0.0));
    }
}
