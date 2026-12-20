#include "sky.h"
#include <math.h>

// v runs from the zenith (0) to the horizon (1).
Color SkyColor(Sky sky, float v)
{
    const float angle = sky.phase + 2.0f * PI * v * sky.bands;
    const float third = 2.0f * PI / 3.0f;
    return (Color){
        sky.gain * (1.0f + sky.amplitude * sinf(angle)),
        sky.gain * (1.0f + sky.amplitude * sinf(angle + third)),
        sky.gain * (1.0f + sky.amplitude * sinf(angle - third)),
        255
    };
}
