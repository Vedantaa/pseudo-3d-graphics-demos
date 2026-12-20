#ifndef RAYCASTER_H
#define RAYCASTER_H

#include "raylib.h"
#include "../../sources/map/map.h"

typedef struct
{
    Vector2 position;
    float distance;
} RayHit;

RayHit CastRay(const Map *map, Vector2 origin, float angle);

#endif
