#ifndef VISUAL_PARAMS_H
#define VISUAL_PARAMS_H
#include <stdbool.h>
#include "../../operations/terrain/texture.h"

typedef struct
{
    bool enabled;
    float distortion;    // Fraction of a texture repeat
    float waves;         // Whole cycles join across tile edges
    float solarisation;  // Radians per unit of tone
} WallParameters;

typedef struct
{
    float fov;
    int stripWidth;
    WallParameters wall;
    GroundParameters ground;
} VisualParameters;

VisualParameters CreateVisualParameters(void);

#endif
