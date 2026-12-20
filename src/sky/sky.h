#ifndef SKY_H
#define SKY_H

#include "raylib.h"

typedef struct
{
    float colorHz, pulseHz;
    float bands;                   // Colour cycles from zenith to horizon
    float amplitude, pulseDepth;   // Fractions from 0 to 1
    float phaseOffset;             // Radians
    float colorPhase, pulsePhase;  // Accumulated radians
} Sky;

Sky AdvanceSky(Sky sky, float dt);
Color SkyColor(Sky sky, float v);

#endif
