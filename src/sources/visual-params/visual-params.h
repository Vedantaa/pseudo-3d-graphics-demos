#ifndef VISUAL_PARAMS_H
#define VISUAL_PARAMS_H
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
    float fov;
    int stripWidth;
    bool posterise;
    SkyParameters sky;
} VisualParameters;

VisualParameters CreateVisualParameters(void);
VisualParameters UpdateVisualParameters(VisualParameters pars, float dt);

#endif
