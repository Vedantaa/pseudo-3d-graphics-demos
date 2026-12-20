
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "../input/input.h"
#include "../map/map.h"

#define PLAYER_RADIUS 8.0f

typedef struct
{
    Vector2 position;
    float angle;
    float moveSpeed;
} Player;

// Functions
Player CreatePlayer(void);
Player UpdatePlayer(Player player, PlayerInput input, const Map *map,
                    float rotationSpeed, float dt);

#endif
