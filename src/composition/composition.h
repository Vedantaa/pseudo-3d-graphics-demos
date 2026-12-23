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
    double rippleTime;
} Composition;

Composition CreateComposition(uint32_t skySeed);
Composition AdvanceComposition(Composition composition, float dt, float distance, float heading);
Sky ComposeSky(Composition composition);

#endif
