#ifndef COMPOSITION_H
#define COMPOSITION_H

#include "raylib.h"
#include "../operations/sky/sky.h"
#include "../sources/visual-params/visual-params.h"

typedef struct
{
    VisualParameters params;
    float colorPhase, pulsePhase;
} Composition;

Composition CreateComposition(void);
Composition AdvanceComposition(Composition composition, float dt);
Sky ComposeSky(Composition composition);
Color CalculateWallColor(float depth);

#endif
