#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "../sources/map/map.h"
#include "../player/player.h"
#include "../composition/composition.h"

typedef struct
{
    int motion, elevation, seed;
} SignalUniforms;

typedef struct
{
    Texture2D cat, wall, sky, rippleSky;
    Shader wallShader, groundShader;
    float wallShadowRange;
    int cameraLoc, groundLoc;
    SignalUniforms wallSignals, groundSignals;
    int enabledLoc, distortionLoc, wavesLoc, solarisationLoc;
} RenderAssets;

bool LoadRenderAssets(RenderAssets *assets, bool hasSprites);
void UnloadRenderAssets(RenderAssets assets);
void DrawFrame(const Map *map, Player player, Composition composition, RenderAssets assets);

#endif
