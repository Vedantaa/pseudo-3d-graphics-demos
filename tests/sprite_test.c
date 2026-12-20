#include "../src/sprite/sprite.h"
#include <assert.h>

static int draws;

// Capture the projected strips without opening a graphics window.
void CaptureStrip(Texture2D texture, Rectangle src, Rectangle dst,
                    Vector2 origin, float rotation, Color tint)
{
    (void)texture;
    (void)origin;
    (void)rotation;
    (void)tint;
    assert(src.x == 0 && src.width == 16);
    assert(dst.x == 16 && dst.y == 16 && dst.height == 32);
    draws++;
}

int main(void)
{
    Image image = LoadImage("assets/sprites/cat-eff.png");
    assert(image.data);
    UnloadImage(image);

    Map map;
    assert(LoadMap(&map, "tests/sprite_map.txt"));
    assert(map.spriteCount == 2);
    assert(GetTile(&map, 3, 1) == TILE_EMPTY);
    Player player = {.position = {2.5f * TILE_SIZE, 1.5f * TILE_SIZE}};
    Texture2D texture = {.id = 1, .width = 32, .height = 32};
    Rectangle view = {0, 0, 64, 64};
    // One cat behind the camera, right half of the other behind a wall.
    float depths[] = {128, 128, 32, 32};
    DrawSprites(&map, player, texture, view, 32, depths, 16);
    assert(draws == 1);
    return 0;
}
