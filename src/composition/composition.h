#ifndef COMPOSITION_H
#define COMPOSITION_H

#include "raylib.h"
#include "../operations/signals/signals.h"
#include "../sources/visual-params/visual-params.h"

typedef struct
{
    VisualParameters params;
    float pulsePhase, waterPhase;
    float groundDrift;
    Signals signals;
} Composition;

Composition CreateComposition(uint32_t skySeed);
Composition AdvanceComposition(Composition composition, float dt, float distance, float heading, float height);

#endif
