#include "renderer.h"
#include "../raycaster/raycaster.h"
#include "raylib.h"
#include <math.h>

#define MAP_PANEL_SIZE 512

static Vector2 MapPoint(Vector2 point, float scale)
{
    return (Vector2){point.x * scale, point.y * scale};
}

Color CalculateWallColor(float depth)
{
    const float attenuation = 0.020f;
    const float brightness = 1.0f / (1.0f + attenuation * depth);

    const Color light = SKYBLUE;
    const Color shadow = MAROON;

    return (Color){
        shadow.r + (light.r - shadow.r) * brightness,
        shadow.g + (light.g - shadow.g) * brightness,
        shadow.b + (light.b - shadow.b) * brightness,
        255
    };
}

static void DrawMap(const Map *map, int tileSize)
{
    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            if (GetTile(map, x, y) == TILE_WALL)
            {
                DrawRectangle(
                    x * tileSize,
                    y * tileSize,
                    tileSize - 1,
                    tileSize - 1,
                    GOLD
                );
            }
        }
    }
}

static void Draw3DView(const Map *map, Player player, Parameters pars, float scale)
{
    const int viewX = MAP_PANEL_SIZE;
    const int viewWidth = GetScreenWidth() - viewX;
    const int viewHeight = GetScreenHeight();
    const int numRays = viewWidth / pars.stripWidth;
    const float fov = pars.fov * DEG2RAD;
    const float projectionDistance = (viewWidth / 2.0f) / tanf(fov / 2.0f);

    DrawRectangle(viewX, 0, viewWidth, viewHeight / 2, DARKBLUE);
    DrawRectangle(viewX, viewHeight / 2, viewWidth, viewHeight / 2, DARKGRAY);

    for (int i = 0; i < numRays; i++)
    {
        float offset = (i + 0.5f) * pars.stripWidth - viewWidth / 2.0f;
        float rayAngle = player.angle + atanf(offset / projectionDistance);
        RayHit hit = CastRay(map, player.position, rayAngle);

        // Show the ray on the top-down map.
        DrawLineV(MapPoint(player.position, scale), MapPoint(hit.position, scale), GREEN);
        if (!hit.hitWall)
        {
            continue;
        }
        DrawCircleV(MapPoint(hit.position, scale), fmaxf(1, 4 * scale), BLUE);

        // Project perpendicular distance to avoid fisheye distortion.
        float depth = hit.distance * cosf(rayAngle - player.angle);
        float wallHeight = TILE_SIZE * 4.0f * projectionDistance / fmaxf(depth, 0.01f);
        int wallX = viewX + i * pars.stripWidth;
        int wallY = (viewHeight - wallHeight) / 2;
        Color wallColor = CalculateWallColor(depth);
        DrawRectangle(wallX, wallY, pars.stripWidth, wallHeight, wallColor);
    }
}

static void DrawParameters(Parameters pars)
{
    DrawText("PARAMETERS", 10, 530, 20, GOLD);

    DrawText(TextFormat("FOV: %.1f", pars.fov),
             10, 565, 20, WHITE);

    DrawText(TextFormat("Rotation speed: %.2f [PgUp/PgDn]", pars.rotationSpeed),
             10, 595, 20, WHITE);

    DrawText(TextFormat("Strip width: %d", pars.stripWidth),
             10, 625, 20, WHITE);

    DrawText("[R] Reset", 10, 665, 20, GRAY);
}

void DrawFrame(const Map *map, Player player, Parameters pars)
{
    BeginDrawing();
    ClearBackground(BLACK);
    int longest = map->width > map->height ? map->width : map->height;
    int tileSize = MAP_PANEL_SIZE / longest;
    float scale = (float)tileSize / TILE_SIZE;
    DrawMap(map, tileSize);
    Draw3DView(map, player, pars, scale);
    DrawCircleV(MapPoint(player.position, scale), fmaxf(2, PLAYER_RADIUS * scale), RED);
    DrawParameters(pars);
    DrawFPS(10, 10);
    EndDrawing();
}
