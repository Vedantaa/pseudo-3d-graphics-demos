use crate::{
    Rectangle, TILE_SIZE, Vector2, projection_tuning::EYE_HEIGHT_TILES,
    wall_tuning::WALL_HEIGHT_TILES,
};
use std::ffi::c_int;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Projection {
    pub view: Rectangle,
    pub origin: Vector2,
    pub angle: f32,
    pub distance: f32,
    pub strip_width: c_int,
    pub elevation: f32,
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

#[unsafe(export_name = "EyeHeightTiles")]
pub extern "C" fn eye_height_tiles() -> f32 {
    EYE_HEIGHT_TILES
}

impl Projection {
    pub fn eye(&self) -> f32 {
        EYE_HEIGHT_TILES * TILE_SIZE + self.elevation
    }

    pub fn row(&self, elevation: f32, depth: f32) -> f32 {
        let horizon = self.view.y + self.view.height * 0.5;
        (horizon + project_height(self.eye() - elevation, self.distance, depth)).round()
    }
}

// Encode ray slope and inverse depth in the source rectangle for ground.fs.
// A zero projection scale marks water and solid riser spans.
#[unsafe(export_name = "GroundSource")]
pub extern "C" fn ground_source(
    p: Projection,
    strip: c_int,
    destination: Rectangle,
    projection_scale: f32,
) -> Rectangle {
    if projection_scale <= 0.0 {
        return Rectangle::default();
    }
    let x = p.view.x + (strip * p.strip_width) as f32;
    let horizon = p.view.y + p.view.height * 0.5;
    let left = (x - p.view.x - p.view.width * 0.5) / p.distance;
    let width = p.strip_width as f32 / p.distance;
    Rectangle {
        x: left,
        y: (destination.y - horizon) / projection_scale,
        width,
        height: destination.height / projection_scale,
    }
}

#[unsafe(export_name = "ProjectWall")]
pub extern "C" fn project_wall(
    p: Projection,
    strip: c_int,
    height: c_int,
    depth: f32,
    clip_bottom: f32,
) -> Rectangle {
    let roof = height as f32 * crate::TILE_SIZE * WALL_HEIGHT_TILES;
    let top = p.row(roof, depth).max(p.view.y);
    let bottom = p.row(0.0, depth).min(clip_bottom);
    Rectangle {
        x: p.view.x + (strip * p.strip_width) as f32,
        y: top,
        width: p.strip_width as f32,
        height: (bottom - top).max(0.0),
    }
}

// Keep texture and shadow coordinates fixed in the world as the camera rises.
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
        y: (wall.y - horizon) * scale - p.elevation * height as f32 / crate::TILE_SIZE,
        width: 1.0,
        height: wall.height * scale,
    }
}
