#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "../map/map.h"
#include "../pars/pars.h"
#include "../player/player.h"

Color CalculateWallColor(float depth);
void DrawFrame(const Map *map, Player player, Parameters pars, Texture2D cat);

#endif
