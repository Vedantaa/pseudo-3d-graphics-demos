#include "../src/operations/projection/projection.h"
#include "../src/operations/raycaster/raycaster.h"
#include <assert.h>
#include <math.h>

int main(void)
{
    Projection view = {
        .view = {0, 0, 640, 480},
        .angle = 0.5f,
        .distance = ProjectionDistance(640, 90),
        .stripWidth = 128
    };
    assert(fabsf(view.distance - 320) < 0.001f);
    assert(RayAngle(view, 2) == view.angle);
    assert(RayAngle(view, 0) < view.angle && RayAngle(view, 4) > view.angle);

    // Rays stop at the edge even without an explicit border wall.
    Map map = {.width = 3, .height = 3};
    RayHit hit = CastRay(&map, (Vector2){TILE_SIZE, TILE_SIZE}, 0);
    assert(hit.position.x == 3 * TILE_SIZE && hit.distance == 2 * TILE_SIZE);

    // A slanted ray reaches the wall exactly, even between whole distance units.
    map.tiles[1][2] = TILE_WALL;
    hit = CastRay(&map, (Vector2){96.5f, 80}, atanf(0.5f));
    assert(fabsf(hit.position.x - 128) < 0.001f);
    assert(fabsf(hit.position.y - 95.75f) < 0.001f);
    assert(fabsf(hit.distance - hypotf(31.5f, 15.75f)) < 0.001f);

    hit = CastRay(&map, (Vector2){96, 96}, -PI / 2);
    assert(hit.position.y == 0 && hit.distance == 96);
    hit = CastRay(&map, (Vector2){64, 96}, PI);
    assert(hit.position.x == 0 && hit.distance == 64);

    // Touching only the corner of the wall skips directly into the diagonal cell.
    hit = CastRay(&map, (Vector2){96, 96}, PI / 4);
    assert(hit.position.x == 192 && hit.position.y == 192);

    // Opposite faces read left to right from the viewer's side.
    Vector2 eye = {80, 80};
    assert(fabsf(CastRay(&map, eye, 0).u - 0.25f) < 0.001f);
    assert(fabsf(CastRay(&map, eye, PI).u - 0.75f) < 0.001f);
    assert(fabsf(CastRay(&map, eye, PI / 2).u - 0.75f) < 0.001f);
    assert(fabsf(CastRay(&map, eye, -PI / 2).u - 0.25f) < 0.001f);

    // Every ray meets the same flat wall, 128 units ahead.
    for (int i = 0; i < 5; i++)
    {
        float angle = RayAngle(view, i);
        float distance = 128 / cosf(angle - view.angle);
        float depth = PerpendicularDepth(distance, angle, view.angle);
        assert(fabsf(ProjectHeight(64, view.distance, depth) - 160) < 0.001f);
    }
    assert(LoadMap(&map, "level-maps/skyline.txt"));
    Vector2 spawn = {(map.spawnX + 0.5f) * TILE_SIZE, (map.spawnY + 0.5f) * TILE_SIZE};
    RayLayers layers = CastRayLayers(&map, spawn, 0);
    assert(layers.count == 3);
    assert(layers.hits[0].height == 1 && layers.hits[0].distance == 224);
    assert(layers.hits[1].height == 3 && layers.hits[1].distance == 480);
    assert(layers.hits[2].height == 9 && layers.hits[2].distance == 800);

    // The foreground covers rows 112..367. Only the exposed top can show.
    Rectangle front = ProjectWall(view, 2, 1, 320, 480);
    assert(front.y == 112 && front.height == 256);
    Rectangle behind = ProjectWall(view, 2, 2, 640, front.y);
    assert(behind.y == 48 && behind.height == 64);
    assert(ProjectWall(view, 2, 2, 1280, front.y).height == 0);
    Rectangle tower = ProjectWall(view, 2, 9, 800, behind.y);
    assert(tower.y == 0 && tower.height == behind.y);
    // Four repeats per standard wall. Occlusion crops the same texture.
    Rectangle source = WallSource(view, front, 320, 0.5f, 178, 172);
    assert(source.x == 89 && source.width == 1);
    assert(source.y == -344 && source.height == 688);
    source = WallSource(view, behind, 640, 0.5f, 178, 172);
    assert(source.y == -1032 && source.height == 344);
    // A west-facing wall sees the sun. Its east face shades itself.
    Map scene = {.width = 8, .height = 8};
    scene.tiles[5][5] = TILE_WALL;
    Vector2 west = {5 * TILE_SIZE, 5.75f * TILE_SIZE};
    Vector2 east = {6 * TILE_SIZE, 5.5f * TILE_SIZE};
    assert(WallShadowHeight(&scene, west) == 0);
    assert(WallShadowHeight(&scene, east) == 4);
    // Two tiles west, the light ray has risen two tile widths.
    scene.tiles[4][2] = TILE_WALL;
    assert(fabsf(WallShadowHeight(&scene, west) - 2) < 0.001f);
    scene.tiles[4][2] = 3;
    assert(fabsf(WallShadowHeight(&scene, west) - 10) < 0.001f);
    return 0;
}
