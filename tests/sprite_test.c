#include "../src/operations/sprite/sprite.h"
#include <assert.h>

int main(void)
{
    Image image = LoadImage("assets/sprites/cat-eff.png");
    assert(image.data);
    UnloadImage(image);

    Map map;
    assert(LoadMap(&map, "tests/sprite_map.txt"));
    assert(map.spriteCount == 2);
    assert(GetTile(&map, 3, 1) == TILE_EMPTY);
    Projection view = {
        .view = {0, 0, 64, 64},
        .origin = {2.5f * TILE_SIZE, 1.5f * TILE_SIZE},
        .distance = 32,
        .stripWidth = 16
    };
    Vector2 imageSize = {32, 32};
    ProjectedSprite visible[MAX_SPRITES];
    // One cat behind the camera, right half of the other behind a wall.
    assert(ProjectSprites(&map, view, imageSize, visible) == 1);
    float depths[] = {128, 128, 32, 32};
    int strips = 0;
    for (int i = 0; i < 4; i++)
    {
        SpriteStrip strip = ClipSprite(visible[0], imageSize, i * view.stripWidth,
                                      view.stripWidth, depths[i]);
        if (strip.dst.width == 0) continue;
        assert(strip.src.x == 0 && strip.src.width == 16);
        assert(strip.dst.x == 16 && strip.dst.y == 16 && strip.dst.height == 32);
        strips++;
    }
    assert(strips == 1);

    // Climbing moves the sprite down on screen without changing its size.
    view.elevation = 10;
    assert(ProjectSprites(&map, view, imageSize, visible) == 1);
    assert(visible[0].bounds.y == 21 && visible[0].bounds.height == 32);
    return 0;
}
