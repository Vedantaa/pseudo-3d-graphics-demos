#ifndef SKY_H
#define SKY_H

#include "raylib.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    float colorHz, pulseHz;
    float bands;                   // Colour cycles from zenith to horizon
    float amplitude, pulseDepth;   // Fractions from 0 to 1
    float phaseOffset;             // Radians
} SkyParameters;

typedef struct
{
    float phase, bands;
    float amplitude, gain;
    float drift, heading; // Accumulated wind and movement distance, and view angle in radians
    uint32_t seed;
    bool julia;
} Sky;

SkyParameters SkyDefaults(void);
SkyParameters AdjustSky(SkyParameters sky, SkyParameters directions, float dt);
float AdvanceSkyDrift(float drift, float colorHz, float dt, float distance);
// Normalized view coordinates, with v running from zenith to horizon.
Color SkyColor(Sky sky, float u, float v);

#endif
