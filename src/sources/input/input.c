#include "input.h"
#include "raylib.h"
#include <limits.h>

uint32_t RandomSkySeed(void)
{
    return GetRandomValue(0, INT_MAX - 1);
}

static float Direction(int decrease, int increase)
{
    return IsKeyDown(increase) - IsKeyDown(decrease);
}

FrameInput ReadFrameInput(void)
{
    bool reset = IsKeyPressed(KEY_R);
    return (FrameInput){
        .reset = reset,
        .resetSeed = reset ? RandomSkySeed() : 0,
        .rotationSpeed = Direction(KEY_PAGE_DOWN, KEY_PAGE_UP),
        .player = {
            .forward = Direction(KEY_S, KEY_W),
            .strafe = Direction(KEY_A, KEY_D),
            .turn = Direction(KEY_LEFT, KEY_RIGHT),
            .sprint = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT),
            .jump = IsKeyPressed(KEY_SPACE)
        },
        .visual = {
            .fov = Direction(KEY_DOWN, KEY_UP),
            .wider = IsKeyPressed(KEY_E),
            .narrower = IsKeyPressed(KEY_Q),
            .toggleSky = IsKeyPressed(KEY_Y),
            .toggleWall = IsKeyPressed(KEY_T),
            .switchPanel = IsKeyPressed(KEY_TAB),
            .scaleOrDrift = Direction(KEY_Z, KEY_X),
            .contrastOrBands = Direction(KEY_C, KEY_V),
            .speedOrAmplitude = Direction(KEY_B, KEY_N),
            .responseOrPhase = Direction(KEY_F, KEY_G),
            .pulseRate = Direction(KEY_H, KEY_J),
            .pulseDepth = Direction(KEY_K, KEY_L)
        }
    };
}
