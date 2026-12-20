#include "raylib.h"
#include "player.h"


Player CreatePlayer(void)
{
    Player player = {
        .position = {256.0f, 256.0f},
        .angle = 0.0f,
        .moveSpeed = 150.0f,
        .rotationSpeed = 2.0f
    };

    return player;
}

