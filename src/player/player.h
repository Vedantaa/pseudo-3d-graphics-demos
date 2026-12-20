#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "../sources/map/map.h"
#include "../sources/mov-params/mov-params.h"

#define PLAYER_RADIUS 8.0f

typedef struct
{
    Vector2 position;
    float angle;
    MovementParameters movement;
} Player;

typedef struct
{
    float forward;
    float strafe;
    float turn;
    bool sprint;
} PlayerInput;

// Functions
Player CreatePlayer(void);
PlayerInput ReadPlayerInput(void);
Player UpdatePlayer(Player player, PlayerInput input, const Map *map, float dt);

#endif
