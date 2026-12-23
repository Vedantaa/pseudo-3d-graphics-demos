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

Dark square panels cover the dry floor. A slow pulse lights the inset
squares and frames, driven by time and travel. Stair treads retain their
warm tint and puddles keep their blue ripples. The sky starts black,
with white pixel bursts that spread into fading gray rings. The ripples
spread across an invisible plane fixed above the level. Walk or strafe
to see them move in perspective. Climb or jump to get closer to the plane.
Press **Y** to cycle through ripples, oil slicks, Julia fractals, and clouds. Distance
travelled also advances the Julia zoom cycle and cloud drift.

Tune the ripple sky in `src/tuning/ripple.rs` and rebuild with `make run`.
`PLANE_HEIGHT_TILES` sets the elevation above the zero-height floor. Keep
it above the camera's highest jump. `IMPACT_CELL_TILES` sets the spacing of
the regions that spawn impacts, and `BURST_INTERVAL` sets the time between
impacts in each region. `EXPANSION_SPEED` is in tiles per second.
`FADE_START_TILES` and `FADE_END_TILES` control the fade toward the horizon.
In `src/tuning/visual.h`, lower the ripple texture resolution for larger
pixels or change `DEFAULT_SKY_MODE` to select the starting sky.

The oil sky uses the same overhead plane. Dark patches drift across it,
with iridescent bands that shift as you turn or move. Passing ripples bend
and brighten the bands. In `src/tuning/oil.rs`, adjust `COVERAGE` for the
amount of oil, `DRIFT` for its motion, `WAVE_HEIGHT` for the strength of the
ripples, and `PALETTE` for the colours.

For the Julia sky, edit `src/tuning/fractal.rs`. Start with `C_REAL` and
`C_IMAG` for the shape, then adjust `CENTER` and `ZOOM` to frame it.
Set `MORPH_RADIUS` and `ZOOM_DEPTH` to zero for a fixed shape and scale.
`PALETTE` colours escaping points and `INTERIOR` colours the remaining points.
`ITERATIONS` limits work per pixel.

**Tab** switches between ground and sky controls. Hold the first key to
decrease a value or the second to increase it. **R** restores the defaults
and picks a new pattern for the clouds and ripple impacts.

| Keys | Ground (initial panel) | Julia and cloud skies |
| --- | --- | --- |
| Z / X | Pattern scale | Morph and zoom rate / cloud drift |
| C / V | Contrast | Julia colour density / cloud bands |
| B / N | Idle speed | Amplitude |
| F / G | Movement response | Phase offset |
| H / J | | Pulse rate |
| K / L | | Pulse depth |

Set both ground speed and movement response to zero to freeze the pattern
in world space. Edit the panel palette, joint width and inset sizes in
`src/tuning/ground.glsl`. Other ground and sky tuning also lives in
`src/tuning/`.
The GLSL tuning files are loaded when the demo starts, so restart after
editing them. Rust operation values are compiled into the demo and require
a rebuild.

## Jumping

Press **Space** to jump. Steer with WASD or hold Shift to travel farther.
Release and press Space again after landing for the next jump. From the
starting position, try **Shift + W + Space** to clear the first puddle.
Walk off the side of a high stair to fall, or jump to reach a low ledge. Solid walls always
block movement.

Tune launch speed and gravity in `src/tuning/jump.rs`. The current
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
`src/tuning/terrain.rs`. Collision uses the ground underfoot while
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

## Where to make changes

- **Live inputs** come from `src/sources/input/`. The parameter modules under
  `src/sources/` update live values from signed directions and button presses.
- **Artistic tuning** lives in `src/tuning/`. Edit `movement.h` and `visual.h`
  for C defaults and control limits, including wall FX. The Rust files hold
  values for jump, projection, sky, terrain and walls. Rebuild after changing
  C or Rust. Restart to reload `ground.glsl` and `wall.glsl`.
- **Calculations** live in `src/operations/`. Each CPU operation pairs a Rust
  implementation with a C header. Keep shared layouts in `lib.rs` aligned
  with raylib and `src/sources/map/map.h`. Pixel effects live in `shaders/`.

`src/frame.c` connects the player and composition without a window. The
renderer loads assets and sends the resulting values to raylib.
