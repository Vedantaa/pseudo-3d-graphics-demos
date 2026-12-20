#include "signals.h"
#include "raylib.h"
#include <math.h>

// Integrate frequency in Hz so speed changes keep the phase continuous.
float AdvancePhase(float phase, float hz, float dt)
{
    const float turn = 2.0f * PI;
    return fmodf(phase + turn * hz * dt, turn);
}

// Starts at full strength and dips to 1 - depth at half a cycle.
float Pulse(float phase, float depth)
{
    return 1.0f - depth * (0.5f - 0.5f * cosf(phase));
}
