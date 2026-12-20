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
