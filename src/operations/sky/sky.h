#ifndef SKY_H
#define SKY_H

#include "raylib.h"
#include <stdint.h>
#include "../projection/projection.h"
#include "../signals/signals.h"
typedef enum
{
    SKY_JULIA,
    SKY_CLOUDS,
    SKY_RIPPLES,
    SKY_OIL,
    SKY_CUSTOM
} SkyMode;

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
    float drift;          // Accumulated wind and movement distance
    SkyMode mode;
    Signals signals;
} Sky;

SkyParameters SkyDefaults(void);
SkyMode ArtworkSkyMode(void);
float AdvanceSkyDrift(float drift, float colorHz, float dt, float distance);
// Normalized coordinates across the upper half of the view. v = 1 is the horizon.
Color SkyColor(Sky sky, Projection view, float u, float v);
// Writes width * height RGBA pixels into the caller's buffer.
void PaintSky(Sky sky, Projection view, Color *pixels, int width, int height);

#endif
