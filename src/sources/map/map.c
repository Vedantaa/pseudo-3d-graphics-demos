#include "map.h"
#include <stdio.h>
#include <string.h>

bool LoadMap(Map *map, const char *path)
{
    FILE *file = fopen(path, "r");
    if (!file)
    {
        perror(path);
        return false;
    }

    *map = (Map){.spawnX = -1};
    bool hasSpawn = false;
    bool afterGrid = false;
    char line[MAX_MAP_WIDTH + 3];
    int row = 0;
    const char *error = NULL;
    while (fgets(line, sizeof line, file))
    {
        row++;
        int width = (int)strcspn(line, "\r\n");
        if (!width)
        {
            afterGrid = map->height > 0;
            continue;
        }
        // Allow a bulleted legend after a blank line, as in lvl1.txt.
        if (afterGrid && strncmp(line, "- ", 2) == 0)
            continue;
        if (afterGrid || width > MAX_MAP_WIDTH || map->height >= MAX_MAP_HEIGHT ||
            (map->width && map->width != width))
        {
            error = "expected a rectangular grid up to 100x100";
            break;
        }

        map->width = width;
        int y = map->height++;
        for (int x = 0; x < width; x++)
        {
            char tile = line[x];
            if (tile >= '1' && tile <= '9')
            {
                map->tiles[y][x] = (Tile)(tile - '0');
                continue;
            }
            if (tile == '~' || (tile >= 'a' && tile <= 'h'))
            {
                map->ground[y][x] = tile == '~' ? -1 : tile - 'a' + 1;
                continue;
            }
            if (tile == 'C')
            {
                if (map->spriteCount == MAX_SPRITES)
                {
                    error = "too many sprites";
                    break;
                }
                int index = map->spriteCount++;
                map->sprites[index].x = x;
                map->sprites[index].y = y;
            }
            else if (tile != '#' && tile != '.' && tile != 'P')
            {
                error = "expected #, 1-9, ., a-h, ~, C or P";
                break;
            }
            if (tile == 'P' && hasSpawn)
            {
                error = "multiple player spawns";
                break;
            }
            map->tiles[y][x] = tile == '#' ? TILE_WALL : TILE_EMPTY;
            if (tile == 'P' || (tile == '.' && map->spawnX < 0))
            {
                map->spawnX = x;
                map->spawnY = y;
                hasSpawn = tile == 'P';
            }
        }
        if (error) break;
    }
    if (ferror(file)) error = "read failed";
    fclose(file);
    if (!error && map->spawnX < 0) error = "no open tile";
    if (error) fprintf(stderr, "%s:%d: %s\n", path, row, error);
    return !error;
}

Tile GetTile(const Map *map, int x, int y)
{
    if (x < 0 || x >= map->width || y < 0 || y >= map->height)
        return TILE_WALL;
    return map->tiles[y][x];
}
