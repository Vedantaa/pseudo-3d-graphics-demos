#include "visual-params.h"
#include "../../tuning/visual.h"
#include <math.h>

VisualParameters CreateVisualParameters(void)
{
    return (VisualParameters){
        .fov = DEFAULT_FOV,
        .stripWidth = DEFAULT_STRIP_WIDTH,
        .wall = {
            .enabled = DEFAULT_WALL_FX,
            .distortion = DEFAULT_DISTORTION,
            .waves = DEFAULT_WAVES,
            .solarisation = DEFAULT_SOLARISATION
        },
        .ground = GroundDefaults(),
        .sky = SkyDefaults(),
        .skyMode = DEFAULT_SKY_MODE,
        .editGround = true
    };
}

VisualParameters UpdateVisualParameters(VisualParameters pars, VisualInput input, float dt)
{
    float fov = pars.fov + input.fov * FOV_RATE * dt;
    pars.fov = fminf(MAX_FOV, fmaxf(MIN_FOV, fov));

    if (input.wider) pars.stripWidth *= 2;
    if (input.narrower) pars.stripWidth /= 2;
    if (pars.stripWidth < MIN_STRIP_WIDTH) pars.stripWidth = MIN_STRIP_WIDTH;
    if (pars.stripWidth > MAX_STRIP_WIDTH) pars.stripWidth = MAX_STRIP_WIDTH;

    if (input.toggleSky) pars.skyMode = (pars.skyMode + 1) % SKY_MODE_COUNT;
    if (input.toggleWall) pars.wall.enabled = !pars.wall.enabled;
    if (input.switchPanel) pars.editGround = !pars.editGround;
    if (pars.editGround)
    {
        pars.ground = AdjustGround(pars.ground, input.scaleOrDrift, input.contrastOrBands,
                                   input.speedOrAmplitude, input.responseOrPhase, dt);
    }
    else if (pars.skyMode == SKY_CLOUDS || pars.skyMode == SKY_JULIA)
    {
        SkyParameters directions = {
            .colorHz = input.scaleOrDrift,
            .bands = input.contrastOrBands,
            .amplitude = input.speedOrAmplitude,
            .phaseOffset = input.responseOrPhase,
            .pulseHz = input.pulseRate,
            .pulseDepth = input.pulseDepth
        };
        pars.sky = AdjustSky(pars.sky, directions, dt);
    }
    return pars;
}
