#ifndef RAYCASTER_H
#define RAYCASTER_H

#include "raylib.h"
#include "../map/map.h"

typedef struct
{
    Vector2 position;
    float distance;
    bool hitWall;
} RayHit;

// Functions
RayHit CastRay(const Map *map, Vector2 origin, float angle);

#endif
