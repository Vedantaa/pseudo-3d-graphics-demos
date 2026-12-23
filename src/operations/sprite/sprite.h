#ifndef SPRITE_H
#define SPRITE_H

#include "raylib.h"
#include "../projection/projection.h"
#include "../../sources/map/map.h"

typedef struct
{
    float depth;
    Rectangle bounds;
} ProjectedSprite;

typedef struct
{
    Rectangle src, dst;
} SpriteStrip;

Vector2 SpriteCenter(const Map *map, int index);
int ProjectSprites(const Map *map, Projection projection, Vector2 imageSize,
                   ProjectedSprite visible[MAX_SPRITES]);
SpriteStrip ClipSprite(ProjectedSprite sprite, Vector2 imageSize,
                       float x, int stripWidth, float wallDepth, int clipRow);

#endif
