#include "composition.h"
#include "../tuning/visual.h"
#include "../operations/terrain/terrain.h"
#include "../operations/signals/signals.h"

Composition CreateComposition(uint32_t skySeed)
{
    return (Composition){.params = CreateVisualParameters(), .skySeed = skySeed};
}

Composition AdvanceComposition(Composition composition, float dt, float distance, float heading)
{
    SkyParameters sky = composition.params.sky;
    composition.heading = heading;
    if (dt <= 0) return composition;
    composition.rippleTime += dt;
    composition.groundDrift = AdvanceGroundDrift(composition.groundDrift, composition.params.ground, dt, distance);
    composition.skyDrift = AdvanceSkyDrift(composition.skyDrift, sky.colorHz, dt, distance);
    composition.colorPhase = AdvancePhase(composition.colorPhase, sky.colorHz, dt);
    composition.pulsePhase = AdvancePhase(composition.pulsePhase, sky.pulseHz, dt);
    composition.waterPhase = AdvanceWater(composition.waterPhase, dt);
    return composition;
}

// Combine the two signals once per frame, before sampling the sky.
Sky ComposeSky(Composition composition)
{
    SkyParameters sky = composition.params.sky;
    return (Sky){
        .drift = composition.skyDrift,
        .heading = composition.heading,
        .seed = composition.skySeed,
        .mode = composition.params.skyMode,
        .rippleTime = composition.rippleTime,
        .phase = composition.colorPhase + sky.phaseOffset,
        .bands = sky.bands,
        .amplitude = sky.amplitude,
        .gain = SKY_BASE_GAIN * Pulse(composition.pulsePhase, sky.pulseDepth)
    };
}
