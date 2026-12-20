#include "input.h"
#include "raylib.h"

PlayerInput ReadPlayerInput(void)
{
    return (PlayerInput){
        .forward = IsKeyDown(KEY_W) - IsKeyDown(KEY_S),
        .strafe = IsKeyDown(KEY_D) - IsKeyDown(KEY_A),
        .turn = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT),
        .sprint = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)
    };
}
