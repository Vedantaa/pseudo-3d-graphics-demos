#ifndef JUMP_H
#define JUMP_H

#include "raylib.h"
#include "../../sources/map/map.h"

typedef struct
{
    float feet;      // Absolute height above the base plane in world units
    float velocity;  // World units per second, positive upwards
    bool airborne;
} JumpState;

JumpState StartJump(const Map *map, Vector2 position);
JumpState AdvanceJump(JumpState jump, const Map *map, Vector2 position, float dt);
// For one axis-aligned movement substep shorter than a tile.
void CheckDrop(JumpState *jump, const Map *map, Vector2 from, Vector2 to, float *remaining);
bool CanCrossLedge(JumpState jump, const Map *map, Vector2 from, Vector2 to, float dt);
bool ClearsGround(JumpState jump, int8_t level);

#endif
