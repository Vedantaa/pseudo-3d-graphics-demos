#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "../sources/map/map.h"
#include "../player/player.h"
#include "../composition/composition.h"

typedef struct
{
    Texture2D cat, wall;
    Shader wallShader;
} RenderAssets;

void DrawFrame(const Map *map, Player player, Composition composition, RenderAssets assets);

#endif
