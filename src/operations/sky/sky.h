#ifndef SKY_H
#define SKY_H

#include "raylib.h"

typedef struct
{
    float phase, bands;
    float amplitude, gain;
} Sky;

Color SkyColor(Sky sky, float v);

#endif
