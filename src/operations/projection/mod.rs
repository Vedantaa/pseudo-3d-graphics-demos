use crate::{Rectangle, Vector2};
use std::ffi::c_int;

#[repr(C)]
pub struct Projection {
    pub view: Rectangle,
    pub origin: Vector2,
    pub angle: f32,
    pub distance: f32,
    pub strip_width: c_int,
}

#[unsafe(export_name = "ProjectionDistance")]
pub extern "C" fn projection_distance(width: f32, fov_degrees: f32) -> f32 {
    (width / 2.0) / (fov_degrees.to_radians() / 2.0).tan()
}

#[unsafe(export_name = "RayAngle")]
pub extern "C" fn ray_angle(p: Projection, strip: c_int) -> f32 {
    let offset = (strip as f32 + 0.5) * p.strip_width as f32 - p.view.width / 2.0;
    p.angle + (offset / p.distance).atan()
}

// Measure along the camera axis to avoid fisheye distortion.
#[unsafe(export_name = "PerpendicularDepth")]
pub extern "C" fn perpendicular_depth(distance: f32, ray_angle: f32, view_angle: f32) -> f32 {
    distance * (ray_angle - view_angle).cos()
}

#[unsafe(export_name = "ProjectHeight")]
pub extern "C" fn project_height(height: f32, distance: f32, depth: f32) -> f32 {
    height * distance / depth.max(0.01)
}
