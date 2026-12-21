#include "player.h"
#include "../operations/terrain/terrain.h"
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
        .sprint = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT),
        .jump = IsKeyPressed(KEY_SPACE)
    };
}

static float TileDistanceSquared(Vector2 center, int x, int y)
{
    float nearX = fminf((x + 1) * TILE_SIZE, fmaxf(x * TILE_SIZE, center.x));
    float nearY = fminf((y + 1) * TILE_SIZE, fmaxf(y * TILE_SIZE, center.y));
    float dx = center.x - nearX;
    float dy = center.y - nearY;
    return dx * dx + dy * dy;
}

static bool Blocked(const Map *map, Vector2 from, Vector2 center, JumpState jump, float dt)
{
    int cx = (int)floorf(center.x / TILE_SIZE);
    int cy = (int)floorf(center.y / TILE_SIZE);
    if (GetTile(map, cx, cy) != TILE_EMPTY) return true;
    if (jump.airborne)
    {
        if (!CanCrossLedge(jump, map, from, center, dt)) return true;
    }
    else if (!CanStep(map, from, cx, cy)) return true;

    int left = (int)floorf((center.x - PLAYER_RADIUS) / TILE_SIZE);
    int right = (int)floorf((center.x + PLAYER_RADIUS) / TILE_SIZE);
    int top = (int)floorf((center.y - PLAYER_RADIUS) / TILE_SIZE);
    int bottom = (int)floorf((center.y + PLAYER_RADIUS) / TILE_SIZE);

    for (int y = top; y <= bottom; y++)
    {
        for (int x = left; x <= right; x++)
        {
            float distance2 = TileDistanceSquared(center, x, y);
            if (distance2 >= PLAYER_RADIUS * PLAYER_RADIUS) continue;
            if (GetTile(map, x, y) != TILE_EMPTY) return true;
            if (jump.airborne)
            {
                if (ClearsGround(jump, map->ground[y][x])) continue;
            }
            else if (CanStep(map, from, x, y) && CanStep(map, center, x, y))
                continue;

            // Landing with part of the footprint over a ledge must still
            // allow sliding along or moving away from that edge.
            if (distance2 < TileDistanceSquared(from, x, y)) return true;
        }
    }
    return false;
}

static void TryMoveAxis(Player *player, const Map *map, float distance, bool xAxis,
                        float *remaining)
{
    Vector2 next = player->position;
    if (xAxis)
        next.x += distance;
    else
        next.y += distance;

    if (!Blocked(map, player->position, next, player->jump, *remaining))
    {
        CheckDrop(&player->jump, map, player->position, next, remaining);
        player->position = next;
    }
}

static Player MovePlayer(Player player, PlayerInput input, const Map *map, float dt)
{
    float length = hypotf(input.forward, input.strafe);
    float speed = fmaxf(0, player.movement.moveSpeed) * (input.sprint ? 2.0f : 1.0f);
    float distance = length > 0 ? speed * dt : 0;
    int steps = distance > 0 ? (int)ceilf(distance / PLAYER_RADIUS) : 1;
    float scale = length > 0 ? distance / (steps * length) : 0;

    // Rotate local forward and right into world coordinates.
    float c = cosf(player.angle);
    float s = sinf(player.angle);
    float dx = (input.forward * c - input.strafe * s) * scale;
    float dy = (input.forward * s + input.strafe * c) * scale;

    // Advance the camera and arc together, even if a fall fits in one frame.
    float stepTime = dt / steps;
    for (int i = 0; i < steps; i++)
    {
        float remaining = stepTime;
        float feet = player.jump.airborne ? player.jump.feet : GroundHeight(map, player.position);
        float cameraLag = player.elevation - feet;
        if (dx != 0) TryMoveAxis(&player, map, dx, true, &remaining);
        if (dy != 0) TryMoveAxis(&player, map, dy, false, &remaining);

        if (player.jump.airborne)
        {
            player.jump = AdvanceJump(player.jump, map, player.position, remaining);
            player.elevation = player.jump.feet;
            if (player.jump.airborne)
                player.elevation += FollowHeight(0, cameraLag, stepTime);
        }
        else
        {
            player.elevation = FollowGround(map, player.position, player.elevation, stepTime);
        }
    }
    return player;
}

Player UpdatePlayer(Player player, PlayerInput input, const Map *map, float dt)
{
    player.angle += input.turn * player.movement.rotationSpeed * dt;
    if (dt <= 0.0f) return player;
    if (input.jump && !player.jump.airborne)
        player.jump = StartJump(map, player.position);

    return MovePlayer(player, input, map, dt);
}
