#ifndef TERRAIN_H
#define TERRAIN_H

#include "../raycaster/raycaster.h"
#include "../sprite/sprite.h"
#include "../projection/projection.h"

float GroundHeight(const Map *map, Vector2 position);
bool CanStep(const Map *map, Vector2 from, int x, int y);
float FollowGround(const Map *map, Vector2 position, float elevation, float dt);
float FollowHeight(float target, float elevation, float dt);
Color GroundColor(int level);
float AdvanceWater(float phase, float dt);

// Opaque runs from the bottom of the view upward. Allocate view.height slots.
// Returns the number of spans and fills the usual wall layers in the same pass.
typedef struct
{
    int top;
    Color color;
    float projectionScale; // Divide by rows below horizon for depth in tiles, zero for solid spans
} GroundSpan;

// Sprites are sorted far to near. Supply one output clip row per sprite.
int CastViewRay(const Map *map, Projection view, float angle, float waterPhase,
                RayLayers *walls, GroundSpan *spans,
                const ProjectedSprite *sprites, int spriteCount, int *clipRows);

#endif
