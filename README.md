Making raycasted visual demos

Now with digital differential analyzer raycasting



![Terrain demo screenshot](readme-images/example.png)

## Walk the terraces

Run `make run` and hold **W** to cross a shallow puddle, climb eight steps,
walk over the landing and descend. Use WASD to move, left/right arrows to turn
and Shift to sprint. Hold the down arrow to narrow the field of view to about
110 degrees for a closer look. The overhead map shows steps in peach and
puddles in blue.

## Ground and sky

Gray stone with pale veins shifts continuously underfoot. Stair treads retain
their warm tint and puddles keep their blue ripples. Three layers of gray
clouds drift at different speeds. Turning pans the sky. Walking and sprinting
accelerate both effects according to the distance you actually move.

**Tab** switches between ground and sky controls. Hold the first key to
decrease a value or the second to increase it. **R** restores the defaults
and generates a new cloud pattern.

| Keys | Ground (initial panel) | Sky |
| --- | --- | --- |
| Z / X | Pattern scale | Drift rate |
| C / V | Contrast | Vertical cloud density |
| B / N | Idle speed | Amplitude |
| F / G | Movement response | Phase offset |
| H / J | | Pulse rate |
| K / L | | Pulse depth |

Set both ground speed and movement response to zero to freeze the pattern
in world space. Tune ground defaults in `src/operations/terrain/texture.rs`
and the slate and chalk colors in `src/operations/shaders/ground.fs`.
Sky defaults, wind, tint and movement response live in
`src/operations/sky/mod.rs`.

## Jumping

Press **Space** to jump. Steer with WASD or hold Shift to travel farther.
Release and press Space again after landing for the next jump. From the
starting position, try **Shift + W + Space** to clear the first puddle.
Walk off the side of a high stair to fall, or jump to reach a low ledge. Solid walls always
block movement.

Tune launch speed and gravity in `src/operations/jump/mod.rs`. The current
arc rises 36 world units and lasts 0.6 seconds on level ground. Keep the
eye at the peak below the top of a standard wall, even from the highest step.

## ASCII levels
The default level is `level-maps/terraces.txt`. Run
`./build/demo level-maps/skyline.txt` for the original layered wall scene.

Use `.` for open ground, `P` for spawn and `C` for a sprite. A wall marked
`#` or `1` is four tile widths high. Digits `2` through `9` multiply that
height. All walls start at ground level and block movement.

Use `a` through `h` for walkable elevations. Each letter adds 10 world units
above the previous level. Repeat letters for landings. A `~` tile is a
shallow puddle 8 units below ground. You can walk up one step at a time. Larger
drops start a fall. Leave a flat tile between water and the first stair
so you can walk back up.
For example, `P.~.abccba.` crosses water and climbs to a two-tile landing.

Tune step height, puddle depth, camera speed and ripple frequency in
`src/operations/terrain/mod.rs`. Collision uses the ground underfoot while
the camera eases to the new height. Ground spans and wall hits share one
ray traversal. Keep the highest landing below the lowest camera eye height.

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
