# Project structure

An artist should be able to change one effect’s colours, movement response
and mathematics in one file. Use the [README](README.md#create-an-artwork)
for the current editing paths, signal names and units.

## Current layout

| Location | Responsibility |
| --- | --- |
| `src/artwork/sky.rs` | Prepare the oil sky sampler. |
| `src/artwork/sky/` | Each sky has its own file. The shared pulse and drift are in `shared.rs`. |
| `src/artwork/ground.glsl`, `wall.glsl` | Define the floor and wall appearance, including their palettes and modulation. |
| `src/operations/` | Supply reusable algorithms such as radial waves, noise and projection. Keep numerical tolerances and unit conversions with the algorithms. |
| `src/settings/` | Hold engine configuration such as gravity, movement speed, camera height, field of view and resolution. |
| `src/sources/`, `src/player/` | Read maps and movement input, then resolve movement, collisions and camera motion. |
| `src/composition/` | Collect shared signals and advance common phases once per frame. |
| `src/renderer/` | Load assets, pass signals to shaders and draw the full-window scene. |

Artwork calls reusable operations. An operation should accept coordinates
and values without needing to know which artwork uses it. Keep a shared
surface definition in one place when two effects use the same geometry.

## Where to experiment

- [Oil](src/artwork/sky/oil.rs) contains its palette, drift, thickness and
  interference formula. Edit `drift(signals)` to change motion once per
  frame. For movement-sensitive drift, add a rate times `signals.distance`
  to the offset. The current formula uses elapsed seconds.
- [Oil surface](src/artwork/sky/surface.rs) defines the overhead plane and
  the waves that bend the oil film.
- [Ground](src/artwork/ground.rs) computes drift. [Ground GLSL](src/artwork/ground.glsl)
  draws the gravel. [Terrain](src/artwork/terrain.rs) colours puddles and steps.
- [Wall](src/artwork/wall.rs) defines sunlight and depth tint. [Wall GLSL](src/artwork/wall.glsl)
  transforms the photograph and shades it. [Scene](src/artwork/scene.h)
  sets the seed, shared pulse frequency and wall parameters passed from C.
