# making-game | Interactive art prototype


**Current state** — The 3D artwork is in the design phase. No 3D scene, shaders, build setup or user artwork have been integrated. The only working experiment is a separate 2D movement demo. The last technical discussion covered how a beginner could write a psychedelic wall shader.

## Creative direction

The user wants a walkable, first-person audiovisual artwork. Doom is a reference for the perspective and the combination of three-dimensional environments with flat character sprites. The user plans to supply their own edited images. The main attraction is the constantly changing, intensely psychedelic walls.

Movement should influence the artwork. A promising first interaction is to let a photograph breathe gently while the viewer stands still, then ripple and shift colour as they walk. Preserve enough detail for the photograph and figures to remain legible. Combat, enemies, weapons, objectives and a win condition are outside the current scope.

## Proposed architecture

These are recommendations from the conversation. The user has shown interest in raylib and has not committed to a target platform or build system.

| Area | Proposed approach |
| --- | --- |
| Stack | C, raylib and GLSL. The examples assume desktop OpenGL 3.3 and GLSL `#version 330`. Check the actual target before choosing a shader version. |
| Perspective | Use `Camera3D` with perspective projection and real 3D geometry. This supports flexible room shapes and materials without implementing a software raycaster or a custom sector renderer. |
| Navigation | Start with `UpdateCamera(&camera, CAMERA_FIRST_PERSON)`. Handle wall collision separately on the XZ plane and keep eye height stable. Use actual displacement after collision for movement effects. |
| World | Begin with one room, a floor and textured walls. Use a mesh with UV coordinates and a material for each wall style. Simple `DrawCube` calls are useful for blocking out the space. |
| Characters | Display edited images with transparency using `DrawBillboard()`. Keep the sprite material separate from wall effects. Sprite sheets can come later. |
| Effects | Begin with a fragment shader on the wall material. It changes surface appearance while geometry and collisions stay fixed. Vertex displacement and full-screen post-processing are optional later steps. |

A possible level format is a 2D integer grid shared by rendering and collision. The suggested codes were `0` empty, `1` solid wall, `2` animated wall, `3` photograph, `4` portal, `5` interactive object and `6` sound source. Only solid tiles should block movement. No map format is implemented.

## Shader handoff

The conversation explored four inline GLSL examples in order of complexity. None has been compiled or run.

1. Offset the red, green and blue sine waves in time to make a colour cycle.
2. Sum waves along the horizontal, vertical and diagonal texture axes to generate plasma.
3. Offset the image sampling coordinates with sine and cosine to make a photograph flow.
4. Combine liquid distortion, circular ripples and a shifting palette. Blend with the photograph using an intensity value driven by movement.

The core of the fourth example is below. It assumes raylib's default desktop vertex shader, one image bound as `texture0`, and per-frame values supplied by C.

```glsl
#version 330
in vec2 fragTexCoord;
out vec4 finalColor;
uniform sampler2D texture0;
uniform float time;
uniform float intensity;

void main() {
    float k = clamp(intensity, 0.0, 1.0);
    vec2 uv = fragTexCoord;
    float d = length(uv - 0.5);
    float pulse = 0.5 + 0.5 * sin(time * 1.5);

    uv.x += sin(uv.y * 15.0 + time) * 0.04 * k;
    uv.y += cos(uv.x * 12.0 - time) * 0.04 * k;
    uv += (uv - 0.5) * sin(d * 30.0 - time * 2.0) * 0.1 * k;

    vec4 photo = texture(texture0, uv);
    vec3 palette = 0.5 + 0.5 * cos(time + d * 15.0
                   + photo.rgb * 5.0 + vec3(0.0, 2.0, 4.0));
    finalColor = vec4(mix(photo.rgb, palette, k * (0.4 + 0.4 * pulse)), photo.a);
}
```

### Connecting the shader to raylib

- Load the fragment shader once with `LoadShader(NULL, "psychedelic.fs")`. This was a proposed filename. Cache the locations of `time` and `intensity` with `GetShaderLocation`.
- Bind the photograph to the wall material's albedo map. For a single-material model, assign `wall.materials[0].shader = shader` and render the model inside `BeginMode3D` and `EndMode3D`.
- Before drawing each frame, pass `(float)GetTime()` and the current intensity using `SetShaderValue` with `SHADER_UNIFORM_FLOAT`. The initial sketch used 0.2 at rest and 1.0 while moving. Smooth the transition using frame time to avoid abrupt jumps. Set intensity to zero when checking the original image.
- UV offsets can cross the image boundaries. Use a seamless repeating texture or fade displacement near the edges for a photograph. Test adjacent walls for discontinuities. A radial pattern centered on each wall will repeat on every tile if each tile has its own 0–1 UVs.

Useful learning references include [The Book of Shaders](https://thebookofshaders.com/), [Shadertoy](https://www.shadertoy.com/) and [raylib shader examples](https://github.com/raysan5/raylib/tree/master/examples/shaders). Shadertoy examples need their inputs and entry point adapted to raylib.

## Previous work and verification

The conversation began with effects triggered by a character's movement cycle. Before the user set the file-writing constraint, the assistant created `foxfire.c`, `foxfire.html` and `foxfire.mp4`. These are a separate side-view fox animation, browser port and nine-second preview. They are optional references for timing and effects.

- The demo uses a fixed 120 Hz simulation, advances stride by distance traveled, emits sparks once per foot contact, and triggers distinct jump, landing and dash effects. It uses additive blending, world-space particles and fading afterimages. For a sprite sheet, trigger a contact once when entering the relevant frame.
- The C movement logic passed headless tests using local declarations in `test/raylib.h`. That header is a test stub. Keep it out of the native application's include path. The earlier workspace lacked a usable raylib installation, so the native window was never run.
- JavaScript input and simulation tests ran under Node. The preview was rendered using a canvas implementation. Chromium could not launch, so a live browser session was not verified. These tests establish no 3D or GLSL functionality.

## Next steps once implementation is requested

The user asked about a weekend prototype. A rough estimate was 12–16 hours with some C experience and a working toolchain. Treat this as a planning estimate. Prioritize a compelling single room over the earlier stretch goal of three connected rooms.

1. Establish target OS, compiler, raylib installation and graphics backend. Identify which user images are available.
2. Build one walkable room with wall collisions, a correctly mapped photograph and one transparent billboard.
3. Verify the unmodified photograph first. Add one horizontal UV wave, then introduce the palette, radial ripples and movement control separately.
4. Check that the viewer can walk and turn without crossing walls, the figure stays readable, and the wall smoothly settles when movement stops. Verify shader compilation and preview on the actual target.
5. If time permits, add ambient audio and a second space. Later ideas include gaze or proximity reactions, audio-driven effects, evolving rooms, impossible spaces and portals.

The user is exploring how the techniques work. Prefer small, editable examples that explain what a change in a number will look like on screen.
