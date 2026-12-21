#ifndef COMPOSITION_H
#define COMPOSITION_H

#include "raylib.h"
#include "../operations/sky/sky.h"
#include "../sources/visual-params/visual-params.h"

typedef struct
{
    VisualParameters params;
    float colorPhase, pulsePhase, waterPhase;
    float groundDrift, skyDrift, heading;
    uint32_t skySeed;
} Composition;

Composition CreateComposition(void);
Composition AdvanceComposition(Composition composition, float dt, float distance, float heading);
Sky ComposeSky(Composition composition);
Color CalculateWallColor(float depth);

#endif
