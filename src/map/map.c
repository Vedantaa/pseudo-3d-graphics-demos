
#include "raylib.h"
#include "map.h"



Map CreateMap(void)
{
    Map map = {
        .tiles = {
            {1,1,1,1,1,1,1,1},
            {1,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,1},
            {1,0,1,0,0,1,0,1},
            {1,0,0,0,0,0,0,1},
            {1,1,1,1,1,1,1,1}
        }
    };

    return map;
}

Tile GetTile(const Map *map, int x, int y)
{
    if (x < 0 || x >= MAP_WIDTH ||
        y < 0 || y >= MAP_HEIGHT)
    {
        return TILE_WALL;
    }

    return map->tiles[y][x];
}


void DrawMap(const Map *map)
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (GetTile(map, x, y) == TILE_WALL)
            {
                DrawRectangle(
                    x * TILE_SIZE,
                    y * TILE_SIZE,
                    TILE_SIZE - 1,
                    TILE_SIZE - 1,
                    GOLD
                );
            }
        }
    }
}

