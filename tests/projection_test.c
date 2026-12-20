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

    // Every ray meets the same flat wall, 128 units ahead.
    for (int i = 0; i < 5; i++)
    {
        float angle = RayAngle(view, i);
        float distance = 128 / cosf(angle - view.angle);
        float depth = PerpendicularDepth(distance, angle, view.angle);
        assert(fabsf(ProjectHeight(64, view.distance, depth) - 160) < 0.001f);
    }
    return 0;
}
