
#ifndef MAP_H
#define MAP_H
#include <stdbool.h>

#define MAX_MAP_WIDTH 100
#define MAX_MAP_HEIGHT 100
#define TILE_SIZE 64

typedef enum
{
    TILE_EMPTY = 0,
    TILE_WALL = 1
} Tile;

typedef struct
{
    int width, height;
    int spawnX, spawnY;
    Tile tiles[MAX_MAP_HEIGHT][MAX_MAP_WIDTH];
} Map;


//funcs
bool LoadMap(Map *map, const char *path);
Tile GetTile(const Map *map, int x, int y);

#endif

