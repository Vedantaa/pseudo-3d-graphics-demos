#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "../sources/map/map.h"
#include "../player/player.h"
#include "../composition/composition.h"

void DrawFrame(const Map *map, Player player, Composition composition, Texture2D cat);

#endif
