Making raycasted visual demos

Now with digital differential analyzer raycasting

## ASCII levels
Run `make && ./build/demo level-maps/skyline.txt` to see three overlapping
walls straight ahead. The default level is unchanged.

Use `.` for open ground, `P` for spawn and `C` for a sprite. A wall marked
`#` or `1` is four tile widths high. Digits `2` through `9` multiply that
height. All walls start at ground level and block movement.

The raycaster records increasing heights along each ray. Projection uses
the same eye height for every wall and clips each farther strip at the
highest visible edge so far. The nearest hit still sets sprite visibility
and the endpoint on the overhead map.


## Wall texture

All walls use `assets/walls/wall.png`. Replace the PNG and restart the demo
to change it. The image repeats once per tile in each direction. Wall FX starts on. Press
`T` to toggle distortion, solarisation and four-colour posterisation together.
Walls cast shadows in both modes. The sun shines from the upper left of
the map. Press `Q` to narrow the strips for more detail along shadow edges.

## Build and test

Install GCC, Make, raylib with its development files, and Rust 1.85+ with Cargo.
Run `make run` from the repository root or `make test` for the C test suite.
Use `make operations` to build just the Rust static library.

C owns the map, input, and raylib rendering. CPU operations
pair a C header with a Rust implementation in `src/operations/<module>/mod.rs`.
GPU operations live in `src/operations/shaders/`. Tune wall distortion, wave
count and solarisation in `CreateVisualParameters()`. The renderer passes
these values to `wall.fs` once per frame.
Keep the shared layouts in `lib.rs` synchronized with raylib and
`src/sources/map/map.h`, including map dimensions, sprite capacity, and tile size.
