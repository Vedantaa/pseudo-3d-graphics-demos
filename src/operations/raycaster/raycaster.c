#include "raycaster.h"
#include <math.h>

RayHit CastRay(const Map *map, Vector2 origin, float angle)
{
    Vector2 position = origin;
    const Vector2 direction = {cosf(angle), sinf(angle)};

    // GetTile treats the map boundary as a wall, so every ray ends in a hit.
    for (;;)
    {
        position.x += direction.x;
        position.y += direction.y;
        int x = (int)floorf(position.x / TILE_SIZE);
        int y = (int)floorf(position.y / TILE_SIZE);
        if (GetTile(map, x, y) == TILE_WALL)
            break;
    }

    float dx = position.x - origin.x;
    float dy = position.y - origin.y;
    return (RayHit){position, sqrtf(dx * dx + dy * dy)};
}
