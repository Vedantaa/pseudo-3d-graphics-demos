#include "visual-params.h"
#include "../../settings/visual.h"
#include "../../artwork/scene.h"
#include <math.h>

VisualParameters CreateVisualParameters(void)
{
    return (VisualParameters){
        .fov = fminf(MAX_FOV, fmaxf(MIN_FOV, DEFAULT_FOV)),
        .stripWidth = DEFAULT_STRIP_WIDTH > 0 ? DEFAULT_STRIP_WIDTH : 1,
        .wall = {
            .enabled = DEFAULT_WALL_FX,
            .distortion = DEFAULT_DISTORTION,
            .waves = DEFAULT_WAVES,
            .solarisation = DEFAULT_SOLARISATION
        },
        .ground = GroundDefaults(),
        .sky = SkyDefaults(),
        .skyMode = ArtworkSkyMode()
    };
}
