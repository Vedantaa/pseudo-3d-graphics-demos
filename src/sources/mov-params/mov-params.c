#include "mov-params.h"
#include "../../tuning/movement.h"
#include <math.h>

MovementParameters CreateMovementParameters(void)
{
    return (MovementParameters){
        .moveSpeed = MOVE_SPEED,
        .rotationSpeed = DEFAULT_ROTATION_SPEED
    };
}

MovementParameters UpdateMovementParameters(MovementParameters pars, float direction, float dt)
{
    float speed = pars.rotationSpeed + direction * ROTATION_SPEED_RATE * dt;
    pars.rotationSpeed = fminf(MAX_ROTATION_SPEED, fmaxf(MIN_ROTATION_SPEED, speed));
    return pars;
}
