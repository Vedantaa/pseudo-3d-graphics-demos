#ifndef SPRITE_H
#define SPRITE_H

#include "../player/player.h"

Vector2 SpriteCenter(const Map *map, int index);
void DrawSprites(const Map *map, Player player, Texture2D texture, Rectangle view,
                 float projectionDistance, const float *wallDepth, int stripWidth);

#endif
