
#ifndef MAP_H
#define MAP_H
#include <stdbool.h>
#include <stdint.h>

#define MAX_MAP_WIDTH 100
#define MAX_MAP_HEIGHT 100
#define MAX_SPRITES 128
#define TILE_SIZE 64

typedef enum
{
    TILE_EMPTY = 0,
    TILE_WALL = 1,
    TILE_MAX_HEIGHT = 9
} Tile;

typedef struct
{
    int width, height;
    int spawnX, spawnY;
    int spriteCount;
    struct { int x, y; } sprites[MAX_SPRITES];
    Tile tiles[MAX_MAP_HEIGHT][MAX_MAP_WIDTH];
    int8_t ground[MAX_MAP_HEIGHT][MAX_MAP_WIDTH]; // -1 water, 0 flat, 1..8 steps
} Map;


//funcs
bool LoadMap(Map *map, const char *path);
Tile GetTile(const Map *map, int x, int y);

#endif

