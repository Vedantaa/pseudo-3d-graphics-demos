#include "composition.h"
#include <limits.h>
#include "../operations/terrain/terrain.h"
#include "../operations/signals/signals.h"

Composition CreateComposition(void)
{
    return (Composition){.params = CreateVisualParameters(), .skySeed = GetRandomValue(0, INT_MAX - 1)};
}

Composition AdvanceComposition(Composition composition, float dt, float distance, float heading)
{
    SkyParameters sky = composition.params.sky;
    composition.heading = heading;
    if (dt <= 0) return composition;
    composition.groundDrift = AdvanceGroundDrift(composition.groundDrift, composition.params.ground, dt, distance);
    composition.skyDrift = AdvanceSkyDrift(composition.skyDrift, sky.colorHz, dt, distance);
    composition.colorPhase = AdvancePhase(composition.colorPhase, sky.colorHz, dt);
    composition.pulsePhase = AdvancePhase(composition.pulsePhase, sky.pulseHz, dt);
    composition.waterPhase = AdvanceWater(composition.waterPhase, dt);
    return composition;
}

// Combine the two signals once per frame, before sampling the cloud field.
Sky ComposeSky(Composition composition)
{
    SkyParameters sky = composition.params.sky;
    return (Sky){
        .drift = composition.skyDrift,
        .heading = composition.heading,
        .seed = composition.skySeed,
        .phase = composition.colorPhase + sky.phaseOffset,
        .bands = sky.bands,
        .amplitude = sky.amplitude,
        .gain = 127.5f * Pulse(composition.pulsePhase, sky.pulseDepth)
    };
}

Color CalculateWallColor(float depth)
{
    const float attenuation = 0.010f;
    const float brightness = 1.0f / (1.0f + attenuation * depth);

    const Color light = SKYBLUE;
    const Color shadow = MAROON;

    return (Color){
        shadow.r + (light.r - shadow.r) * brightness,
        shadow.g + (light.g - shadow.g) * brightness,
        shadow.b + (light.b - shadow.b) * brightness,
        255
    };
}
