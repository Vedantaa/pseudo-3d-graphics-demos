#include "visual-params.h"
#include "raylib.h"
#include <math.h>

// Default parameters

VisualParameters CreateVisualParameters(void)
{
    return (VisualParameters){
        .fov = 155.0f,
        .stripWidth = 4,
        .wall = {
            .enabled = true,
            .distortion = 0.025f,
            .waves = 1.0f,
            .solarisation = 3.0f
        },
        .sky = {
            .colorHz = 0.10f,
            .bands = 1.0f,
            .amplitude = 0.9f,
            .phaseOffset = 0.0f,
            .pulseHz = 0.25f,
            .pulseDepth = 0.45f
        }
    };
}

// Keyboard controls

static float Adjust(float value, int down, int up, float step, float low, float high)
{
    value += (IsKeyDown(up) - IsKeyDown(down)) * step;
    return fminf(high, fmaxf(low, value));
}

VisualParameters UpdateVisualParameters(VisualParameters pars, float dt)
{
    // Field of view
    if (IsKeyDown(KEY_UP))
        pars.fov += 30.0f * dt;

    if (IsKeyDown(KEY_DOWN))
        pars.fov -= 30.0f * dt;

    if (IsKeyPressed(KEY_T)) pars.wall.enabled = !pars.wall.enabled;

    // Strip width
    if (IsKeyPressed(KEY_E))
        pars.stripWidth *= 2;

    if (IsKeyPressed(KEY_Q))
        pars.stripWidth /= 2;

    SkyParameters *sky = &pars.sky;
    sky->colorHz = Adjust(sky->colorHz, KEY_Z, KEY_X, 0.1f * dt, -1, 1);
    sky->bands = Adjust(sky->bands, KEY_C, KEY_V, dt, 0, 8);
    sky->amplitude = Adjust(sky->amplitude, KEY_B, KEY_N, 0.5f * dt, 0, 1);
    sky->phaseOffset = Adjust(sky->phaseOffset, KEY_F, KEY_G, PI * dt, 0, 2 * PI);
    sky->pulseHz = Adjust(sky->pulseHz, KEY_H, KEY_J, 0.2f * dt, 0, 1);
    sky->pulseDepth = Adjust(sky->pulseDepth, KEY_K, KEY_L, 0.5f * dt, 0, 1);

    // Parameter limits
    pars.fov = fminf(175.0f, fmaxf(10.0f, pars.fov));

    if (pars.stripWidth < 1)
        pars.stripWidth = 1;

    if (pars.stripWidth > 64)
        pars.stripWidth = 64;

    return pars;
}
