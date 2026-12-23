#include "composition.h"
#include "../artwork/scene.h"
#include "../operations/terrain/terrain.h"
#include "../operations/signals/signals.h"

Composition CreateComposition(uint32_t seed)
{
    return (Composition){.params = CreateVisualParameters(), .signals = {.seed = seed, .pulse = 1.0f}};
}

Composition AdvanceComposition(Composition composition, float dt, float distance, float heading, float height)
{
    SkyParameters sky = composition.params.sky;
    Signals *signals = &composition.signals;
    float rise = height - signals->height;
    signals->heading = heading;
    signals->height = height;
    if (dt <= 0)
    {
        signals->speed = signals->verticalSpeed = 0;
        return composition;
    }
    signals->time += dt;
    signals->distance += distance;
    signals->speed = distance / dt;
    signals->verticalSpeed = rise / dt;
    composition.groundDrift = AdvanceGroundDrift(composition.groundDrift, composition.params.ground, dt, distance);
    composition.skyDrift = AdvanceSkyDrift(composition.skyDrift, sky.colorHz, dt, distance);
    composition.colorPhase = AdvancePhase(composition.colorPhase, sky.colorHz, dt);
    composition.pulsePhase = AdvancePhase(composition.pulsePhase, sky.pulseHz, dt);
    signals->pulse = Pulse(composition.pulsePhase, 1.0f);
    composition.waterPhase = AdvanceWater(composition.waterPhase, dt);
    return composition;
}

// Combine the two signals once per frame, before sampling the sky.
Sky ComposeSky(Composition composition)
{
    SkyParameters sky = composition.params.sky;
    return (Sky){
        .drift = composition.skyDrift,
        .signals = composition.signals,
        .mode = composition.params.skyMode,
        .phase = composition.colorPhase + sky.phaseOffset,
        .bands = sky.bands,
        .amplitude = sky.amplitude,
        .gain = SKY_BASE_GAIN * Pulse(composition.pulsePhase, sky.pulseDepth)
    };
}
