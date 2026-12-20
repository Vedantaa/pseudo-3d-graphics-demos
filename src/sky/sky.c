#include "sky.h"
#include <math.h>

Sky AdvanceSky(Sky sky, float dt)
{
    // Integrate frequency so changing the speed never jumps to a new colour.
    const float turn = 2.0f * PI;
    sky.colorPhase = fmodf(sky.colorPhase + turn * sky.colorHz * dt, turn);
    sky.pulsePhase = fmodf(sky.pulsePhase + turn * sky.pulseHz * dt, turn);
    return sky;
}

Color SkyColor(Sky sky, float v)
{
    const float angle = sky.colorPhase + sky.phaseOffset + 2.0f * PI * v * sky.bands;
    const float third = 2.0f * PI / 3.0f;
    const float pulse = 1.0f - sky.pulseDepth * (0.5f - 0.5f * cosf(sky.pulsePhase));
    const float gain = 127.5f * pulse;
    return (Color){
        gain * (1.0f + sky.amplitude * sinf(angle)),
        gain * (1.0f + sky.amplitude * sinf(angle + third)),
        gain * (1.0f + sky.amplitude * sinf(angle - third)),
        255
    };
}
