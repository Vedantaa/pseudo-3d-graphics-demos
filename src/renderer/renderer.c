#include "renderer.h"
#include "../operations/projection/projection.h"
#include "../operations/raycaster/raycaster.h"
#include "../operations/sky/sky.h"
#include "../operations/sprite/sprite.h"
#include "../sources/visual-params/visual-params.h"
#include <math.h>

#define MAP_PANEL_SIZE 512

static Vector2 MapPoint(Vector2 point, float scale)
{
    return (Vector2){point.x * scale, point.y * scale};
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

static void DrawSprites(const Map *map, Projection projection, Texture2D texture,
                        const float *wallDepth)
{
    if (!texture.id) return;

    Vector2 imageSize = {texture.width, texture.height};
    ProjectedSprite visible[MAX_SPRITES];
    int count = ProjectSprites(map, projection, imageSize, visible);
    int numRays = (int)projection.view.width / projection.stripWidth;
    for (int i = 0; i < count; i++)
    {
        Rectangle bounds = visible[i].bounds;
        for (int ray = 0; ray < numRays; ray++)
        {
            float x = projection.view.x + ray * projection.stripWidth;
            if (x >= bounds.x + bounds.width) break;
            SpriteStrip strip = ClipSprite(visible[i], imageSize, x,
                                           projection.stripWidth, wallDepth[ray]);
            if (strip.dst.width > 0)
                DrawTexturePro(texture, strip.src, strip.dst, (Vector2){0}, 0, WHITE);
        }
    }
}

static void Draw3DView(const Map *map, Player player, Composition composition, float scale, Texture2D cat)
{
    const int viewX = MAP_PANEL_SIZE;
    const int viewWidth = GetScreenWidth() - viewX;
    const int viewHeight = GetScreenHeight();
    const Projection projection = {
        .view = {viewX, 0, viewWidth, viewHeight},
        .origin = player.position,
        .angle = player.angle,
        .distance = ProjectionDistance(viewWidth, composition.params.fov),
        .stripWidth = composition.params.stripWidth
    };
    const int numRays = viewWidth / projection.stripWidth;
    const Sky sky = ComposeSky(composition);
    const int skyHeight = viewHeight / 2;
    for (int y = 0; y < skyHeight; y++)
    {
        float v = (y + 0.5f) / skyHeight;
        DrawRectangle(viewX, y, viewWidth, 1, SkyColor(sky, v));
    }
    DrawRectangle(viewX, viewHeight / 2, viewWidth, viewHeight / 2, DARKGRAY);

    float wallDepth[numRays];
    for (int i = 0; i < numRays; i++)
    {
        float rayAngle = RayAngle(projection, i);
        RayHit hit = CastRay(map, projection.origin, rayAngle);

        // Show the ray on the top-down map.
        DrawLineV(MapPoint(player.position, scale), MapPoint(hit.position, scale), GREEN);
        DrawCircleV(MapPoint(hit.position, scale), fmaxf(1, 4 * scale), BLUE);

        float depth = PerpendicularDepth(hit.distance, rayAngle, projection.angle);
        wallDepth[i] = depth;
        float wallHeight = ProjectHeight(TILE_SIZE * 4.0f, projection.distance, depth);
        int wallX = viewX + i * projection.stripWidth;
        int wallY = (viewHeight - wallHeight) / 2;
        DrawRectangle(wallX, wallY, projection.stripWidth, wallHeight, CalculateWallColor(depth));
    }

    DrawSprites(map, projection, cat, wallDepth);
}

static void DrawParameters(VisualParameters pars, float rotationSpeed)
{
    DrawText("VIEW", 10, 522, 20, GOLD);
    DrawText(TextFormat("FOV %.1f [Up/Dn]", pars.fov), 10, 552, 18, WHITE);
    DrawText(TextFormat("Turn %.2f [PgUp/Dn]", rotationSpeed), 10, 578, 18, WHITE);
    DrawText(TextFormat("Strip %d [Q/E]", pars.stripWidth), 10, 604, 18, WHITE);
    DrawText("[R] Reset all", 10, 680, 18, LIGHTGRAY);

    SkyParameters sky = pars.sky;
    DrawText("SKY", 230, 522, 20, GOLD);
    DrawText(TextFormat("[Z/X] Colour %.2f Hz", sky.colorHz), 230, 552, 18, WHITE);
    DrawText(TextFormat("[C/V] Bands %.2f", sky.bands), 230, 578, 18, WHITE);
    DrawText(TextFormat("[B/N] Amplitude %.2f", sky.amplitude), 230, 604, 18, WHITE);
    DrawText(TextFormat("[F/G] Phase %.2f rad", sky.phaseOffset), 230, 630, 18, WHITE);
    DrawText(TextFormat("[H/J] Pulse %.2f Hz", sky.pulseHz), 230, 656, 18, WHITE);
    DrawText(TextFormat("[K/L] Depth %.2f", sky.pulseDepth), 230, 682, 18, WHITE);
}

void DrawFrame(const Map *map, Player player, Composition composition, Texture2D cat)
{
    BeginDrawing();
    ClearBackground(BLACK);
    int longest = map->width > map->height ? map->width : map->height;
    int tileSize = MAP_PANEL_SIZE / longest;
    float scale = (float)tileSize / TILE_SIZE;
    DrawMap(map, tileSize);
    Draw3DView(map, player, composition, scale, cat);
    for (int i = 0; i < map->spriteCount; i++)
    {
        Vector2 center = SpriteCenter(map, i);
        DrawCircleV(MapPoint(center, scale), fmaxf(2, tileSize * 0.25f), GOLD);
    }
    DrawCircleV(MapPoint(player.position, scale), fmaxf(2, PLAYER_RADIUS * scale), RED);
    DrawParameters(composition.params, player.movement.rotationSpeed);
    DrawFPS(10, 10);
    EndDrawing();
}
