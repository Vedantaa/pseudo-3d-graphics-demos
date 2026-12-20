#include "mov-params.h"
#include "raylib.h"
#include <math.h>

MovementParameters CreateMovementParameters(void)
{
    return (MovementParameters){
        .moveSpeed = 150.0f,
        .rotationSpeed = 2.0f
    };
}

MovementParameters UpdateMovementParameters(MovementParameters pars, float dt)
{
    if (IsKeyDown(KEY_PAGE_UP))
        pars.rotationSpeed += dt;
    if (IsKeyDown(KEY_PAGE_DOWN))
        pars.rotationSpeed -= dt;

    pars.rotationSpeed = fminf(10.0f, fmaxf(0.1f, pars.rotationSpeed));
    return pars;
}
