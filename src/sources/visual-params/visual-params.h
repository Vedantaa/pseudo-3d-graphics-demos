#ifndef VISUAL_PARAMS_H
#define VISUAL_PARAMS_H
#include <stdbool.h>
#include "../input/input.h"
#include "../../operations/terrain/texture.h"
#include "../../operations/sky/sky.h"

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
    SkyParameters sky;
    GroundParameters ground;
    SkyMode skyMode;
    bool editGround;
} VisualParameters;

VisualParameters CreateVisualParameters(void);
VisualParameters UpdateVisualParameters(VisualParameters pars, VisualInput input, float dt);

#endif
