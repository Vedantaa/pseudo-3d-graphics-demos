#include "../src/operations/sprite/sprite.h"
#include "../src/operations/terrain/terrain.h"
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
        .view = {0, 0, 64, 192},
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
                                      view.stripWidth, depths[i], 192);
        if (strip.dst.width == 0) continue;
        assert(strip.src.x == 0 && strip.src.width == 16);
        assert(strip.dst.x == 16 && strip.dst.y == 128 && strip.dst.height == 32);
        strips++;
    }
    assert(strips == 1);

    // Climbing moves the sprite down on screen without changing its size.
    view.elevation = 10;
    assert(ProjectSprites(&map, view, imageSize, visible) == 1);
    assert(visible[0].bounds.y == 133 && visible[0].bounds.height == 32);
    // A one-step landing under the sprite cancels the camera rise.
    map.ground[1][3] = 1;
    assert(ProjectSprites(&map, view, imageSize, visible) == 1);
    assert(visible[0].bounds.y + visible[0].bounds.height == 160);
    // Two aligned cats with a raised tread between them.
    Map stairs = {.width = 8, .height = 3, .spriteCount = 2,
                  .sprites = {{2, 1}, {5, 1}}};
    view = (Projection){.view = {0, 0, 320, 720}, .origin = {32, 96},
                        .distance = 320, .stripWidth = 4};
    assert(ProjectSprites(&stairs, view, imageSize, visible) == 2);
    GroundSpan spans[720];
    RayLayers walls;
    int rows[2];
    stairs.ground[1][4] = 4;
    CastViewRay(&stairs, view, 0, 0, &walls, spans, visible, 2, rows);
    assert(rows[1] == 680); // Near cat stays visible down to its feet.
    SpriteStrip strip = ClipSprite(visible[0], imageSize, 160, 4, 448, rows[0]);
    assert(strip.dst.y == 424 && strip.dst.height == 34);
    assert(strip.src.y == 0 && strip.src.height == 17);

    stairs.ground[1][4] = 8;
    CastViewRay(&stairs, view, 0, 0, &walls, spans, visible, 2, rows);
    assert(ClipSprite(visible[0], imageSize, 160, 4, 448, rows[0]).dst.width == 0);

    // Moving the high step behind both cats restores the full image.
    stairs.ground[1][4] = 0;
    stairs.ground[1][6] = 8;
    CastViewRay(&stairs, view, 0, 0, &walls, spans, visible, 2, rows);
    assert(rows[0] == 488 && rows[1] == 680);
    return 0;
}
