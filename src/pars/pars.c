#include "pars.h"
#include "raylib.h"
#include <math.h>

// Default parameters

Parameters CreateParameters(void)
{
    return (Parameters){
        .fov = 155.0f,
        .rotationSpeed = 2.0f,
        .stripWidth = 4
    };
}

// Keyboard controls

Parameters UpdateParameters(Parameters pars, float dt)
{
    // Field of view
    if (IsKeyDown(KEY_UP))
        pars.fov += 30.0f * dt;

    if (IsKeyDown(KEY_DOWN))
        pars.fov -= 30.0f * dt;

    // Rotation speed
    if (IsKeyDown(KEY_PAGE_UP))
        pars.rotationSpeed += 1.0f * dt;

    if (IsKeyDown(KEY_PAGE_DOWN))
        pars.rotationSpeed -= 1.0f * dt;

    // Strip width
    if (IsKeyPressed(KEY_E))
        pars.stripWidth *= 2;

    if (IsKeyPressed(KEY_Q))
        pars.stripWidth /= 2;

    // Parameter limits
    pars.fov = fminf(175.0f, fmaxf(10.0f, pars.fov));
    pars.rotationSpeed = fminf(10.0f, fmaxf(0.1f, pars.rotationSpeed));

    if (pars.stripWidth < 1)
        pars.stripWidth = 1;

    if (pars.stripWidth > 64)
        pars.stripWidth = 64;

    // Reset parameters
    if (IsKeyPressed(KEY_R))
        return CreateParameters();

    return pars;
}
