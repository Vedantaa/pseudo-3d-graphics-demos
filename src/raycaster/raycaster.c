#include "raycaster.h"
#include <math.h>

RayHit CastRay(const Map *map, Vector2 origin, float angle)
{
    Vector2 position = origin;

    Vector2 direction = {
        cosf(angle),
        sinf(angle)
    };

    bool hitWall = false;

    while (!hitWall)
    {
        // Move ray forward
        position.x += direction.x;
        position.y += direction.y;

        // Convert world coordinates to tile coordinates
        int mapX = (int)floorf(position.x / TILE_SIZE);
        int mapY = (int)floorf(position.y / TILE_SIZE);

        // Check map boundaries
        if (mapX < 0 || mapX >= MAP_WIDTH ||
            mapY < 0 || mapY >= MAP_HEIGHT)
        {
            break;
        }

        // Check wall collision
        hitWall = GetTile(map, mapX, mapY) == TILE_WALL;
    }

    // Calculate distance
    float dx = position.x - origin.x;
    float dy = position.y - origin.y;

    float distance = sqrtf(dx * dx + dy * dy);

    // Return raycasting result
    RayHit hit = {
        .position = position,
        .distance = distance,
        .hitWall = hitWall
    };

    return hit;
}
