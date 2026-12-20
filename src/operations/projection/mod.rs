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

// The eye stays halfway up a standard wall. Extra stories grow upward.
#[unsafe(export_name = "ProjectWall")]
pub extern "C" fn project_wall(
    p: Projection,
    strip: c_int,
    height: c_int,
    depth: f32,
    clip_bottom: f32,
) -> Rectangle {
    let horizon = p.view.y + p.view.height * 0.5;
    let unit = project_height(crate::TILE_SIZE * 4.0, p.distance, depth);
    let top = (horizon - (height as f32 - 0.5) * unit)
        .round()
        .max(p.view.y);
    let bottom = (horizon + unit * 0.5).round().min(clip_bottom);
    Rectangle {
        x: p.view.x + (strip * p.strip_width) as f32,
        y: top,
        width: p.strip_width as f32,
        height: (bottom - top).max(0.0),
    }
}

// Anchor the repeat at eye level so clipping never rescales the stones.
#[unsafe(export_name = "WallSource")]
pub extern "C" fn wall_source(
    p: Projection,
    wall: Rectangle,
    depth: f32,
    u: f32,
    width: c_int,
    height: c_int,
) -> Rectangle {
    let horizon = p.view.y + p.view.height * 0.5;
    let scale = height as f32 / project_height(crate::TILE_SIZE, p.distance, depth);
    Rectangle {
        x: (u * width as f32).floor(),
        y: (wall.y - horizon) * scale,
        width: 1.0,
        height: wall.height * scale,
    }
}
