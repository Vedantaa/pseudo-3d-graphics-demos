#include "player.h"
#include <math.h>

Player CreatePlayer(void)
{
    return (Player){
        .position = {256.0f, 256.0f},
        .angle = 0.0f,
        .movement = CreateMovementParameters()
    };
}

PlayerInput ReadPlayerInput(void)
{
    return (PlayerInput){
        .forward = IsKeyDown(KEY_W) - IsKeyDown(KEY_S),
        .strafe = IsKeyDown(KEY_D) - IsKeyDown(KEY_A),
        .turn = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT),
        .sprint = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)
    };
}

static bool HitsWall(const Map *map, Vector2 center)
{
    // Only check tiles within the player's bounding box.
    int left = (int)floorf((center.x - PLAYER_RADIUS) / TILE_SIZE);
    int right = (int)floorf((center.x + PLAYER_RADIUS) / TILE_SIZE);
    int top = (int)floorf((center.y - PLAYER_RADIUS) / TILE_SIZE);
    int bottom = (int)floorf((center.y + PLAYER_RADIUS) / TILE_SIZE);

    for (int y = top; y <= bottom; y++)
    {
        for (int x = left; x <= right; x++)
        {
            if (GetTile(map, x, y) == TILE_EMPTY)
                continue;

            // Find the closest point on the tile, including its corners.
            float nearX = fminf((x + 1) * TILE_SIZE, fmaxf(x * TILE_SIZE, center.x));
            float nearY = fminf((y + 1) * TILE_SIZE, fmaxf(y * TILE_SIZE, center.y));
            float dx = center.x - nearX;
            float dy = center.y - nearY;
            if (dx * dx + dy * dy < PLAYER_RADIUS * PLAYER_RADIUS)
                return true;
        }
    }
    return false;
}

Player UpdatePlayer(Player player, PlayerInput input, const Map *map, float dt)
{
    player.angle += input.turn * player.movement.rotationSpeed * dt;

    float length = hypotf(input.forward, input.strafe);
    if (length == 0.0f || player.movement.moveSpeed <= 0.0f || dt <= 0.0f)
        return player;

    // Rotate local forward and right into world coordinates.
    float c = cosf(player.angle);
    float s = sinf(player.angle);
    float distance = player.movement.moveSpeed * (input.sprint ? 2.0f : 1.0f) * dt;

    // Split long moves so a slow frame can't carry us through a wall.
    int steps = (int)ceilf(distance / PLAYER_RADIUS);
    float scale = distance / (steps * length);
    float dx = (input.forward * c - input.strafe * s) * scale;
    float dy = (input.forward * s + input.strafe * c) * scale;

    for (int i = 0; i < steps; i++)
    {
        // Resolve each axis separately to slide along walls.
        Vector2 next = player.position;
        next.x += dx;
        if (!HitsWall(map, next))
            player.position.x = next.x;

        next = player.position;
        next.y += dy;
        if (!HitsWall(map, next))
            player.position.y = next.y;
    }
    return player;
}
