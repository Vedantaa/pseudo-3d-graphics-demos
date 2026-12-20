
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

typedef struct
{
    Vector2 position;
    float angle;
    float moveSpeed;
    float rotationSpeed;
} Player;

// Functions
Player CreatePlayer(void);

#endif
