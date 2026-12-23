#include "input.h"
#include "raylib.h"

static float Direction(int decrease, int increase)
{
    return IsKeyDown(increase) - IsKeyDown(decrease);
}

PlayerInput ReadPlayerInput(void)
{
    return (PlayerInput){
        .forward = Direction(KEY_S, KEY_W),
        .strafe = Direction(KEY_A, KEY_D),
        .turn = Direction(KEY_LEFT, KEY_RIGHT),
        .sprint = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT),
        .jump = IsKeyPressed(KEY_SPACE)
    };
}
