#include "raylib.h"
#include <math.h>

#include "map/map.h"
#include "pars/pars.h"
#include "player/player.h"
#include "raycaster/raycaster.h"

// Constants

#define VIEW_WIDTH 768
#define VIEW_HEIGHT 720
#define VIEW_X 512

static void Draw3DView(const Map *map, Player player, Parameters pars)
{
    const int numRays = VIEW_WIDTH / pars.stripWidth;
    const float fov = pars.fov * DEG2RAD;
    const float projectionDistance = (VIEW_WIDTH / 2.0f) / tanf(fov / 2.0f);

    DrawRectangle(VIEW_X, 0, VIEW_WIDTH, VIEW_HEIGHT / 2, DARKBLUE);
    DrawRectangle(VIEW_X, VIEW_HEIGHT / 2, VIEW_WIDTH, VIEW_HEIGHT / 2, DARKGRAY);

    for (int i = 0; i < numRays; i++)
    {
        float offset = (i + 0.5f) * pars.stripWidth - VIEW_WIDTH / 2.0f;
        float rayAngle = player.angle + atanf(offset / projectionDistance);
        RayHit hit = CastRay(map, player.position, rayAngle);

        // Show the ray on the top-down map.
        DrawLineV(player.position, hit.position, GREEN);
        if (!hit.hitWall)
        {
            continue;
        }
        DrawCircleV(hit.position, 4, BLUE);

        // Project perpendicular distance to avoid fisheye distortion.
        float depth = hit.distance * cosf(rayAngle - player.angle);
        float wallHeight = TILE_SIZE * projectionDistance / fmaxf(depth, 0.01f);
        int wallX = VIEW_X + i * pars.stripWidth;
        int wallY = (VIEW_HEIGHT - wallHeight) / 2;
        DrawRectangle(wallX, wallY, pars.stripWidth, wallHeight, GOLD);
    }
}

int main(void)
{
    InitWindow(1280, 720, "Raylib Visual Experiment");
    SetTargetFPS(60);

    const Map map = CreateMap();
    Player player = CreatePlayer();
    Parameters pars = CreateParameters();

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        pars = UpdateParameters(pars, dt);

        int turn = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
        player.angle += turn * pars.rotationSpeed * dt;

        BeginDrawing();
        ClearBackground(BLACK);
        DrawMap(&map);
        Draw3DView(&map, player, pars);
        DrawCircleV(player.position, 8, RED);
        DrawParameters(pars);
        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
