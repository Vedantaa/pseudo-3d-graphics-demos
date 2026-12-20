
#ifndef MAP_H
#define MAP_H

#define MAP_WIDTH 8
#define MAP_HEIGHT 8
#define TILE_SIZE 64

typedef enum
{
    TILE_EMPTY = 0,
    TILE_WALL = 1
} Tile;

typedef struct
{
    Tile tiles[MAP_HEIGHT][MAP_WIDTH];
} Map;


//funcs
Map CreateMap(void);
Tile GetTile(const Map *map, int x, int y);
void DrawMap(const Map *map);

#endif

