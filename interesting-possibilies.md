# Five ways to structure a functional raycaster

Imagine a photograph on a wall. While you stand still, it breathes gently in time with the sky. When you walk, ripples spread across it. When you push against a wall, the ripples settle because you have stopped moving.

Where should that behaviour live? Each of the five designs below answers a different part of the question. The trees and code sketches describe possible designs for this project. The links point to the existing implementation.

| Design | Question it helps answer |
| --- | --- |
| Functional pipeline | In what order do we calculate a frame? |
| Functional core, imperative shell | Which calculations can we run without a keyboard or window? |
| Immutable state | What needs to survive from one frame to the next? |
| Signal composition | How can different parts of the artwork move together? |
| Mathematical domains | Where should a reusable calculation live? |

## 1. Functional pipeline

Organize the program around the data produced at each stage. Like a MATLAB script, a frame becomes a sequence of calculations whose intermediate results you can inspect.

```text
Keyboard and frame time
        │
        ▼
Updated parameters and player
        │
        ├── View and map → Ray hits → Depths and texture coordinates ─┐
        └── Displacement → Speed → Ripple strength ───────────────────┤
                                                                     ▼
                                                                 Renderer
```

The existing [renderer](src/renderer/renderer.c) already contains a small pipeline. For each strip, it calls `CastRay()`, corrects the distance for perspective and stores the result in `wallDepth`. Then `DrawSprites()` uses those depths to hide parts of a sprite behind walls.

The [projection test](tests/projection_test.c) checks the [wall projection calculations](src/operations/projection/projection.c) independently. Rays hit a flat wall at different distances, but the perpendicular depth and strip height stay constant.

**Trade-off.** Intermediate results are useful for debugging, but storing a full array for every stage costs memory. Keep the per-strip loop where possible. The depth array earns its place because a later stage needs it.

## 2. Functional core, imperative shell

A pure function gives the same result for the same inputs and has no observable side effects. It can still use local variables and loops. The shell handles interactions with the outside world.

```text
Read keys, time and level files             Shell
               │
               ▼
Update movement and animation               Core
Cast rays and calculate colours             Core
               │
               ▼
Send uniforms to GLSL and draw              Shell
```

The [player module](src/player/player.c) already demonstrates this split. `ReadPlayerInput()` reads the keyboard. `UpdatePlayer()` receives the resulting values and a read-only map. The [player test](tests/player_test.c) can therefore simulate a sprint into a wall without opening a window.

The same idea could apply to [visual controls](src/sources/visual-params/visual-params.c). Read the up and down keys once, then pass a direction of −1, 0 or 1 to a calculation like this one.

```c
float AdjustFov(float degrees, int direction, float dt)
{
    float next = degrees + direction * 30.0f * dt;
    return fminf(175.0f, fmaxf(10.0f, next));
}
```

At 30 degrees per second, holding Up for half a second changes 155° to 170°. That gives a simple test with a known answer.

**Trade-off.** Passing input explicitly takes a little more wiring. Start with calculations you want to test or reuse. Pure and impure functions can share a file.

## 3. Immutable state and a single update step

Treat each frame as a transition from one snapshot of the artwork to the next.

```text
Previous state ──┐
Input ───────────┼──→ Update() ──→ Next state ──→ DrawFrame()
Elapsed seconds ─┤                     │
Read-only map ───┘                     └──→ Input state for the next frame
```

A small state value could hold the player and current visual parameters. The map can stay outside it because it is fixed during the simulation. The shell can own textures, shaders and their lifetimes.

```c
typedef struct
{
    Player player;
    Composition composition;
} State;
```

The [composition module](src/composition/composition.c) is a working example. `AdvanceComposition(composition, dt)` receives a copy, advances its phases and returns the new value. The caller decides when to replace the old state.

Keeping the previous player position available for one update also lets the artwork measure what happened after collision detection. For replay, record the initial state, map, input and frame times. That makes a particular walk through the artwork easier to reproduce.

**Trade-off.** Copying a small struct is straightforward in C. Copying an entire map or a screen-sized buffer every frame would be expensive. Keep snapshots small and pass large, unchanged data by const pointer.

## 4. Signal composition

Think of the artwork as a modular synthesizer. A single oscillator can drive several effects, and movement can change the strength of one effect independently.

```text
Sky pulse phase ──→ Sine wave ──┬──→ Sky brightness
                                └──→ Wall ripple ──→ Shader
                                          ▲
Player displacement ──→ Speed ──→ Amplitude
```

Here is one possible calculation for the photograph. The two positions are measured in world units, `dt` in seconds and `phase` in radians.

```c
float WallRipple(Vector2 before, Vector2 after, float dt, float phase)
{
    float distance = hypotf(after.x - before.x, after.y - before.y);
    float speed = dt > 0.0f ? distance / dt : 0.0f;
    float movement = fminf(speed / 300.0f, 1.0f);
    return (0.002f + 0.018f * movement) * sinf(phase);
}
```

At rest, the peak displacement is 0.2% of the texture width. At the current sprint speed of 300 units per second, it reaches 2%. Pressing forward into a wall leaves only the gentle breathing motion. Sliding along the wall still produces ripples.

The composition module could calculate this value once per frame using `composition.pulsePhase`. A fragment shader could apply it to each pixel. Reusing the accumulated phase keeps the motion continuous when the frequency changes.

**Trade-off.** Sharing a signal makes coordination easy. Too many effects moving in perfect synchrony can make the scene feel mechanical. Try a phase offset before adding another oscillator. Ordinary C functions are enough to explore this idea without a reactive programming framework.

## 5. Mathematical domains

Group calculations by the mathematics they use. This becomes useful when several demos share the same techniques.

```text
src/
├── geometry/      Ray intersections, projection and collision
├── dynamics/      Movement and time integration
├── signals/       Oscillators, envelopes and modulation
├── colour/        Palettes and interpolation
├── composition/   Relationships between signals and visual effects
└── rendering/     Drawing, textures and shaders
```

For example, [CastRay()](src/operations/raycaster/raycaster.c) takes an origin, angle and map. The same calculation could measure the distance to the nearest wall straight ahead and use it to change a sound or colour. The geometry code would know nothing about either effect.

**Trade-off.** Shared mathematics becomes easy to find, but tracing one feature may take you through several folders. A good time to extract a reusable function is when a second experiment needs it.

## A small experiment for this project

Keep the current folders and try one shared signal before reorganizing the program.

1. In [main.c](src/main.c), remember the player position immediately before `UpdatePlayer()`.
2. Calculate the ripple from the old and new positions and the existing sky pulse phase.
3. Inspect the value while standing, walking, sprinting and pushing against a wall.
4. Once wall texture coordinates are available, send the value to a shader and compare the same four situations visually.

If several effects start sharing these calculations, collect them in `composition.c`. Keep adjustable values in `visual-params` and drawing in `renderer`. That gives the project one place to read the artistic relationships while keeping the mathematics visible.
