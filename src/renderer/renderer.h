#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "../sources/map/map.h"
#include "../player/player.h"
#include "../visuals/visuals.h"

void DrawFrame(const Map *map, Player player, Visuals visuals, Texture2D cat);

#endif
