//! C owns all state. Exported functions borrow it only for the duration of a call.
#[path = "../tuning/jump.rs"]
mod jump_tuning;
#[path = "../tuning/oil.rs"]
mod oil_tuning;
#[path = "../tuning/projection.rs"]
mod projection_tuning;
#[path = "../tuning/ripple.rs"]
mod ripple_tuning;
#[path = "../tuning/sky.rs"]
mod sky_tuning;
#[path = "../tuning/terrain.rs"]
mod terrain_tuning;
#[path = "../tuning/walls.rs"]
mod wall_tuning;

mod fractal;
#[path = "../tuning/fractal.rs"]
mod fractal_tuning;
mod jump;
mod noise;
mod projection;
mod raycaster;
mod signals;
mod sky;
mod sprite;
mod terrain;
mod wall;
mod waves;

use std::ffi::c_int;

#[repr(C)]
#[derive(Clone, Copy)]
struct Vector2 {
    x: f32,
    y: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
struct Rectangle {
    x: f32,
    y: f32,
    width: f32,
    height: f32,
}

#[repr(C)]
#[derive(Clone, Copy, PartialEq)]
pub struct Color {
    r: u8,
    g: u8,
    b: u8,
    a: u8,
}

impl Color {
    fn rgb([r, g, b]: [u8; 3]) -> Self {
        Self { r, g, b, a: 255 }
    }
}

// Mirror sources/map/map.h. Tile is a C enum with the default GCC layout.
const TILE_SIZE: f32 = 64.0;
const MAX_SPRITES: usize = 128;

#[repr(C)]
struct Cell {
    x: c_int,
    y: c_int,
}

#[repr(C)]
struct Map {
    width: c_int,
    height: c_int,
    spawn_x: c_int,
    spawn_y: c_int,
    sprite_count: c_int,
    sprites: [Cell; MAX_SPRITES],
    tiles: [[c_int; 100]; 100],
    ground: [[i8; 100]; 100],
}
