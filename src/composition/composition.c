#include "composition.h"
#include "../operations/signals/signals.h"

Composition CreateComposition(void)
{
    return (Composition){.params = CreateVisualParameters()};
}

Composition AdvanceComposition(Composition composition, float dt)
{
    SkyParameters sky = composition.params.sky;
    composition.colorPhase = AdvancePhase(composition.colorPhase, sky.colorHz, dt);
    composition.pulsePhase = AdvancePhase(composition.pulsePhase, sky.pulseHz, dt);
    return composition;
}

// Combine the two signals once per frame, before sampling individual rows.
Sky ComposeSky(Composition composition)
{
    SkyParameters sky = composition.params.sky;
    return (Sky){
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
