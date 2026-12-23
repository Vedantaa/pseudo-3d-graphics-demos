Making raycasted visual demos

Now with digital differential analyzer raycasting

## Walk the terraces

Run `make run` and hold **W** to cross a shallow puddle, climb eight steps,
walk over the landing and descend. Use WASD to move, left/right arrows to turn
and Shift to sprint. Press Space to jump and Escape to quit.

## Ground and sky

Dark square panels cover the dry floor. A slow pulse lights the inset
squares and frames, driven by time and travel. Stair treads retain their
warm tint and puddles keep their blue ripples. The Ripples sky has a black background
with white pixel bursts that spread into fading gray rings. The ripples
spread across an invisible plane fixed above the level. Walk or strafe
to see them move in perspective. Climb or jump to get closer to the plane.
Set `SKY` in `src/artwork/sky.rs` to choose between ripples, oil slicks,
Julia fractals, clouds and your own sky. Distance travelled also advances
the Julia zoom cycle and cloud drift.

Tune the ripple sky in `src/artwork/sky/ripples.rs` and rebuild with `make run`.
`PLANE_HEIGHT_TILES` sets the elevation above the zero-height floor. Keep
it above the camera's highest jump. `IMPACT_CELL_TILES` sets the spacing of
the regions that spawn impacts, and `BURST_INTERVAL` sets the time between
impacts in each region. `EXPANSION_SPEED` is in tiles per second.
`FADE_START_TILES` and `FADE_END_TILES` control the fade toward the horizon.
In `src/settings/visual.h`, lower the ripple texture resolution for larger
pixels.

The oil sky uses the same overhead plane. Dark patches drift across it,
with iridescent bands that shift as you turn or move. Passing ripples bend
and brighten the bands. In `src/artwork/sky/oil.rs`, adjust `COVERAGE` for the
amount of oil, `DRIFT` for its motion, `WAVE_HEIGHT` for the strength of the
ripples, and `PALETTE` for the colours.

For the Julia sky, edit `src/artwork/sky/julia.rs`. Start with `C_REAL` and
`C_IMAG` for the shape, then adjust `CENTER` and `ZOOM` to frame it.
Set `MORPH_RADIUS` and `ZOOM_DEPTH` to zero for a fixed shape and scale.
`PALETTE` colours escaping points and `INTERIOR` colours the remaining points.
`ITERATIONS` limits work per pixel.

Ground animation settings live in `src/artwork/ground.rs`. Set
`DEFAULT_SPEED` and `DEFAULT_RESPONSE` to zero for a static pattern.
Edit the panel palette, joint width and inset sizes in
`src/artwork/ground.glsl`.

## Jumping

Press **Space** to jump. Steer with WASD or hold Shift to travel farther.
Release and press Space again after landing for the next jump. From the
starting position, try **Shift + W + Space** to clear the first puddle.
Walk off the side of a high stair to fall, or jump to reach a low ledge. Solid walls always
block movement.

Tune launch speed and gravity in `src/settings/jump.rs`. The current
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

Tune step height, puddle depth and camera speed in
`src/settings/terrain.rs`. Collision uses the ground underfoot while
the camera eases to the new height. Ground spans and wall hits share one
ray traversal. Keep the highest landing below the lowest camera eye height.

The raycaster records increasing heights along each ray. Projection uses
the same eye height for every wall and clips each farther strip at the
highest visible edge so far. The nearest hit sets sprite visibility.


## Wall texture

All walls use `assets/walls/wall.png`. Replace the PNG and restart the demo
to change it. The image repeats once per tile in each direction.
`DEFAULT_WALL_FX` in `src/artwork/scene.h` controls distortion, solarisation
and four-colour posterisation. Walls cast shadows in both modes. Edit
`DEFAULT_STRIP_WIDTH` in `src/settings/visual.h` to adjust strip detail.

## Build and test

Install GCC, Make, raylib with its development files, and Rust 1.85+ with Cargo.
Run `make run` from the repository root or `make test` for the C test suite.
Use `make operations` to build just the Rust static library.

## Create an artwork

The table below gives the current editing paths. For new effects, keep
the palette, adjustable values, signal relationships and colour formula
together in the artwork file. See [Project structure](program-parts.md)
for the layout and an example using the oil sky.

| File | Edit |
| --- | --- |
| `src/artwork/sky.rs` | Select a built-in sky, or choose `SkyStyle::Custom` and edit the example `color` function. It gets screen coordinates from 0 to 1 across the upper half of the view and returns a pixel colour. |
| `src/artwork/ground.glsl` | Edit `groundArtwork` to colour dry ground. Its point is in world tiles multiplied by the configured pattern scale. |
| `src/artwork/wall.glsl` | Edit `wallArtwork` to transform the repeating wall photograph. It gets the texture, UV coordinates, depth tint and configured wall effect values. |

The custom sky, ground and wall functions receive the same frame signals.

| Signal | Meaning |
| --- | --- |
| `time` | Seconds since launch |
| `distance` | Total horizontal travel in world units after collision |
| `speed` | Horizontal world units per second after collision |
| `heading` | Camera direction in radians |
| `height` | Vertical camera offset in world units |
| `vertical_speed` | Rate of change of camera height in world units per second |
| `pulse` | Oscillator output from 0 to 1, driven by `DEFAULT_PULSE_HZ` in `src/artwork/sky/shared.rs` |
| `seed` | Fixed starting seed from `ARTWORK_SEED` in `src/artwork/scene.h` |

For example, set `SkyStyle::Custom` and change the coefficient on
`signals.distance` in the sample to change how quickly travel moves the
rings. In GLSL, you could multiply a colour by `0.5 + 0.5 * signals.pulse`.

Rebuild C or Rust changes with `make run`. Restart the demo for GLSL edits.
Engine configuration lives in `src/settings/`. Edit `visual.h` for the
field of view and resolution, or `movement.h` for walking and turning speeds.
