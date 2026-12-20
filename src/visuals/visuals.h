#ifndef VISUALS_H
#define VISUALS_H

#include "raylib.h"
#include "../operations/sky/sky.h"
#include "../sources/visual-params/visual-params.h"

typedef struct
{
    VisualParameters params;
    float colorPhase, pulsePhase;
} Visuals;

Visuals CreateVisuals(void);
Visuals AdvanceVisuals(Visuals visuals, float dt);
Sky ComposeSky(Visuals visuals);
Color CalculateWallColor(float depth);

#endif
