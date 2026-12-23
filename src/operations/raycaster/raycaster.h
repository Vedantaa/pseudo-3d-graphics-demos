#ifndef RAYCASTER_H
#define RAYCASTER_H

#include "raylib.h"
#include "../../sources/map/map.h"

typedef struct
{
    Vector2 position;
    float distance;
    int height;
    float u;  // Horizontal coordinate on the wall face, in tiles
} RayHit;

// Only increasing heights can emerge above earlier walls.
typedef struct
{
    RayHit hits[TILE_MAX_HEIGHT];
    int count;
} RayLayers;

float WallHeightTiles(void);
float WallShadowHeight(const Map *map, Vector2 position);
RayLayers CastRayLayers(const Map *map, Vector2 origin, float angle);
RayHit CastRay(const Map *map, Vector2 origin, float angle);

#endif
