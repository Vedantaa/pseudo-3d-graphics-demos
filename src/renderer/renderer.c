#include "renderer.h"
#include "../sprite/sprite.h"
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
    const float attenuation = 0.010f;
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

static void Draw3DView(const Map *map, Player player, Parameters pars, float scale, Texture2D cat)
{
    const int viewX = MAP_PANEL_SIZE;
    const int viewWidth = GetScreenWidth() - viewX;
    const int viewHeight = GetScreenHeight();
    const int numRays = viewWidth / pars.stripWidth;
    const float fov = pars.fov * DEG2RAD;
    const float projectionDistance = (viewWidth / 2.0f) / tanf(fov / 2.0f);

    const int skyHeight = viewHeight / 2;
    for (int y = 0; y < skyHeight; y++)
    {
        float v = (y + 0.5f) / skyHeight;
        DrawRectangle(viewX, y, viewWidth, 1, SkyColor(pars.sky, v));
    }
    DrawRectangle(viewX, viewHeight / 2, viewWidth, viewHeight / 2, DARKGRAY);

    float wallDepth[numRays];
    for (int i = 0; i < numRays; i++)
    {
        float offset = (i + 0.5f) * pars.stripWidth - viewWidth / 2.0f;
        float rayAngle = player.angle + atanf(offset / projectionDistance);
        RayHit hit = CastRay(map, player.position, rayAngle);

        // Show the ray on the top-down map.
        DrawLineV(MapPoint(player.position, scale), MapPoint(hit.position, scale), GREEN);
        wallDepth[i] = INFINITY;
        if (!hit.hitWall)
        {
            continue;
        }
        DrawCircleV(MapPoint(hit.position, scale), fmaxf(1, 4 * scale), BLUE);

        // Project perpendicular distance to avoid fisheye distortion.
        float depth = hit.distance * cosf(rayAngle - player.angle);
        wallDepth[i] = depth;
        float wallHeight = TILE_SIZE * 4.0f * projectionDistance / fmaxf(depth, 0.01f);
        int wallX = viewX + i * pars.stripWidth;
        int wallY = (viewHeight - wallHeight) / 2;
        Color wallColor = CalculateWallColor(depth);
        DrawRectangle(wallX, wallY, pars.stripWidth, wallHeight, wallColor);
    }

    Rectangle view = {viewX, 0, viewWidth, viewHeight};
    DrawSprites(map, player, cat, view, projectionDistance, wallDepth, pars.stripWidth);
}

static void DrawParameters(Parameters pars)
{
    DrawText("VIEW", 10, 522, 20, GOLD);
    DrawText(TextFormat("FOV %.1f [Up/Dn]", pars.fov), 10, 552, 18, WHITE);
    DrawText(TextFormat("Turn %.2f [PgUp/Dn]", pars.rotationSpeed), 10, 578, 18, WHITE);
    DrawText(TextFormat("Strip %d [Q/E]", pars.stripWidth), 10, 604, 18, WHITE);
    DrawText("[R] Reset all", 10, 680, 18, LIGHTGRAY);

    Sky sky = pars.sky;
    DrawText("SKY", 230, 522, 20, GOLD);
    DrawText(TextFormat("[Z/X] Colour %.2f Hz", sky.colorHz), 230, 552, 18, WHITE);
    DrawText(TextFormat("[C/V] Bands %.2f", sky.bands), 230, 578, 18, WHITE);
    DrawText(TextFormat("[B/N] Amplitude %.2f", sky.amplitude), 230, 604, 18, WHITE);
    DrawText(TextFormat("[F/G] Phase %.2f rad", sky.phaseOffset), 230, 630, 18, WHITE);
    DrawText(TextFormat("[H/J] Pulse %.2f Hz", sky.pulseHz), 230, 656, 18, WHITE);
    DrawText(TextFormat("[K/L] Depth %.2f", sky.pulseDepth), 230, 682, 18, WHITE);
}

void DrawFrame(const Map *map, Player player, Parameters pars, Texture2D cat)
{
    BeginDrawing();
    ClearBackground(BLACK);
    int longest = map->width > map->height ? map->width : map->height;
    int tileSize = MAP_PANEL_SIZE / longest;
    float scale = (float)tileSize / TILE_SIZE;
    DrawMap(map, tileSize);
    Draw3DView(map, player, pars, scale, cat);
    for (int i = 0; i < map->spriteCount; i++)
    {
        Vector2 center = SpriteCenter(map, i);
        DrawCircleV(MapPoint(center, scale), fmaxf(2, tileSize * 0.25f), GOLD);
    }
    DrawCircleV(MapPoint(player.position, scale), fmaxf(2, PLAYER_RADIUS * scale), RED);
    DrawParameters(pars);
    DrawFPS(10, 10);
    EndDrawing();
}
