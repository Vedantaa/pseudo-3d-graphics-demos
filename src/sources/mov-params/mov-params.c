#include "mov-params.h"
#include "../../settings/movement.h"

MovementParameters CreateMovementParameters(void)
{
    return (MovementParameters){
        .moveSpeed = MOVE_SPEED,
        .rotationSpeed = DEFAULT_ROTATION_SPEED
    };
}
