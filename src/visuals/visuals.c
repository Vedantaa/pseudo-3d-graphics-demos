#include "visuals.h"
#include "../operations/signals/signals.h"

Visuals CreateVisuals(void)
{
    return (Visuals){.params = CreateVisualParameters()};
}

Visuals AdvanceVisuals(Visuals visuals, float dt)
{
    SkyParameters sky = visuals.params.sky;
    visuals.colorPhase = AdvancePhase(visuals.colorPhase, sky.colorHz, dt);
    visuals.pulsePhase = AdvancePhase(visuals.pulsePhase, sky.pulseHz, dt);
    return visuals;
}

// Combine the two signals once per frame, before sampling individual rows.
Sky ComposeSky(Visuals visuals)
{
    SkyParameters sky = visuals.params.sky;
    return (Sky){
        .phase = visuals.colorPhase + sky.phaseOffset,
        .bands = sky.bands,
        .amplitude = sky.amplitude,
        .gain = 127.5f * Pulse(visuals.pulsePhase, sky.pulseDepth)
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
