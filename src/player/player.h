#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "../sources/input/input.h"
#include "../settings/movement.h"
#include "../operations/jump/jump.h"
#include "../sources/map/map.h"
#include "../sources/mov-params/mov-params.h"

typedef struct
{
    Vector2 position;
    float angle;
    float elevation; // Camera offset in world units
    JumpState jump;
    MovementParameters movement;
} Player;

Player CreatePlayer(void);
Player UpdatePlayer(Player player, PlayerInput input, const Map *map, float dt);

#endif
