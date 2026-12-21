#include "visual-params.h"
#include "raylib.h"
#include "../../operations/sky/sky.h"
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
        .ground = GroundDefaults(),
        .sky = SkyDefaults(),
        .editGround = true
    };
}

// Keyboard controls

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

    if (IsKeyPressed(KEY_TAB)) pars.editGround = !pars.editGround;
    if (pars.editGround)
    {
        pars.ground = AdjustGround(pars.ground,
            IsKeyDown(KEY_X) - IsKeyDown(KEY_Z),
            IsKeyDown(KEY_V) - IsKeyDown(KEY_C),
            IsKeyDown(KEY_N) - IsKeyDown(KEY_B),
            IsKeyDown(KEY_G) - IsKeyDown(KEY_F), dt);
    }
    else
    {
        SkyParameters directions = {
            .colorHz = IsKeyDown(KEY_X) - IsKeyDown(KEY_Z),
            .bands = IsKeyDown(KEY_V) - IsKeyDown(KEY_C),
            .amplitude = IsKeyDown(KEY_N) - IsKeyDown(KEY_B),
            .phaseOffset = IsKeyDown(KEY_G) - IsKeyDown(KEY_F),
            .pulseHz = IsKeyDown(KEY_J) - IsKeyDown(KEY_H),
            .pulseDepth = IsKeyDown(KEY_L) - IsKeyDown(KEY_K)
        };
        pars.sky = AdjustSky(pars.sky, directions, dt);
    }

    // Parameter limits
    pars.fov = fminf(175.0f, fmaxf(10.0f, pars.fov));

    if (pars.stripWidth < 1)
        pars.stripWidth = 1;

    if (pars.stripWidth > 64)
        pars.stripWidth = 64;

    return pars;
}
