#include "renderer.h"
#include "../operations/terrain/terrain.h"
#include "rlgl.h"
#include "../operations/projection/projection.h"
#include "../operations/raycaster/raycaster.h"
#include "../operations/sky/sky.h"
#include "../operations/sprite/sprite.h"
#include "../operations/wall/wall.h"
#include <math.h>

#define MAP_PANEL_SIZE 512

static void BeginWallShader(RenderAssets assets, WallParameters wall)
{
    Shader shader = assets.wallShader;
    int enabled = wall.enabled;
    SetShaderValue(shader, assets.enabledLoc, &enabled, SHADER_UNIFORM_INT);
    SetShaderValue(shader, assets.distortionLoc, &wall.distortion, SHADER_UNIFORM_FLOAT);
    SetShaderValue(shader, assets.wavesLoc, &wall.waves, SHADER_UNIFORM_FLOAT);
    SetShaderValue(shader, assets.solarisationLoc, &wall.solarisation, SHADER_UNIFORM_FLOAT);
    BeginShaderMode(shader);
}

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
            Tile tile = GetTile(map, x, y);
            if (map->ground[y][x])
                DrawRectangle(x * tileSize, y * tileSize, tileSize - 1, tileSize - 1,
                              GroundColor(map->ground[y][x]));
            else if (tile != TILE_EMPTY)
            {
                DrawRectangle(
                    x * tileSize,
                    y * tileSize,
                    tileSize - 1,
                    tileSize - 1,
                    tile == TILE_WALL ? GOLD : ORANGE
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

static void DrawSky(Sky sky, Texture2D texture, Projection projection)
{
    Color pixels[texture.height * texture.width];
    PaintSky(sky, projection, pixels, texture.width, texture.height);
    UpdateTexture(texture, pixels);
    Rectangle source = {0, 0, texture.width, texture.height};
    Rectangle view = projection.view;
    view.height *= 0.5f;
    DrawTexturePro(texture, source, view, (Vector2){0}, 0, WHITE);
}

static void BeginGroundShader(RenderAssets assets, Projection view, Composition composition)
{
    GroundParameters ground = composition.params.ground;
    float camera[] = {view.origin.x / TILE_SIZE, view.origin.y / TILE_SIZE,
                      cosf(view.angle), sinf(view.angle)};
    float settings[] = {ground.scale, ground.contrast, composition.groundDrift};
    SetShaderValue(assets.groundShader, assets.cameraLoc, camera, SHADER_UNIFORM_VEC4);
    SetShaderValue(assets.groundShader, assets.groundLoc, settings, SHADER_UNIFORM_VEC3);
    BeginShaderMode(assets.groundShader);
}

static int DrawGround(const Map *map, Projection view, int strip, float angle,
                      float phase, RayLayers *walls)
{
    GroundSpan spans[(int)view.view.height];
    int count = CastViewRay(map, view, angle, phase, walls, spans);
    int bottom = view.view.y + view.view.height;
    int x = view.view.x + strip * view.stripWidth;
    // Use the unit texture to pass ray slope and inverse depth to ground.fs.
    Texture2D unit = {.id = rlGetTextureIdDefault(), .width = 1, .height = 1};
    for (int j = 0; j < count; j++)
    {
        Rectangle dest = {x, spans[j].top, view.stripWidth, bottom - spans[j].top};
        Rectangle uv = GroundSource(view, strip, dest, spans[j].projectionScale);
        DrawTexturePro(unit, uv, dest, (Vector2){0}, 0, spans[j].color);
        bottom = spans[j].top;
    }
    return bottom;
}

typedef struct
{
    float angle;
    int groundClipRow;
    RayLayers layers;
} ViewColumn;

static void DrawWallColumn(const Map *map, Projection projection, int strip,
                           const ViewColumn *column, RenderAssets assets,
                           float *wallDepth)
{
    float clipBottom = column->groundClipRow;
    for (int j = 0; j < column->layers.count && clipBottom > 0; j++)
    {
        const RayHit *hit = &column->layers.hits[j];
        float depth = PerpendicularDepth(hit->distance, column->angle, projection.angle);
        if (j == 0) *wallDepth = depth;
        Rectangle wall = ProjectWall(projection, strip, hit->height, depth, clipBottom);
        if (wall.height > 0)
        {
            Rectangle source = WallSource(projection, wall, depth, hit->u,
                                          assets.wall.width, assets.wall.height);
            Color tint = CalculateWallColor(depth);
            // Opaque walls use vertex alpha to send a shadow height per strip.
            float shadow = WallShadowHeight(map, hit->position);
            tint.a = (unsigned char)roundf(255 * shadow / assets.wallShadowRange);
            DrawTexturePro(assets.wall, source, wall, (Vector2){0}, 0, tint);
            clipBottom = wall.y;
        }
    }
}

static void Draw3DView(const Map *map, Player player, Composition composition, float scale, RenderAssets assets)
{
    const int viewX = MAP_PANEL_SIZE;
    const int viewWidth = GetScreenWidth() - viewX;
    const int viewHeight = GetScreenHeight();
    const Projection projection = {
        .view = {viewX, 0, viewWidth, viewHeight},
        .origin = player.position,
        .angle = player.angle,
        .elevation = player.elevation,
        .distance = ProjectionDistance(viewWidth, composition.params.fov),
        .stripWidth = composition.params.stripWidth
    };
    const int numRays = viewWidth / projection.stripWidth;
    Sky sky = ComposeSky(composition);
    bool overheadWater = sky.mode == SKY_RIPPLES || sky.mode == SKY_OIL;
    DrawSky(sky, overheadWater ? assets.rippleSky : assets.sky, projection);

    BeginGroundShader(assets, projection, composition);
    float wallDepth[numRays];
    Vector2 endpoints[numRays];
    ViewColumn columns[numRays];
    for (int i = 0; i < numRays; i++)
    {
        columns[i].angle = RayAngle(projection, i);
        columns[i].groundClipRow = DrawGround(map, projection, i, columns[i].angle,
                                              composition.waterPhase, &columns[i].layers);
        endpoints[i] = MapPoint(columns[i].layers.hits[0].position, scale);
    }

    EndShaderMode();
    BeginWallShader(assets, composition.params.wall);
    for (int i = 0; i < numRays; i++)
        DrawWallColumn(map, projection, i, &columns[i], assets, &wallDepth[i]);

    EndShaderMode();

    Vector2 start = MapPoint(player.position, scale);
    for (int i = 0; i < numRays; i++)
    {
        DrawLineV(start, endpoints[i], GREEN);
        DrawCircleV(endpoints[i], fmaxf(1, 4 * scale), BLUE);
    }
    DrawSprites(map, projection, assets.cat, wallDepth);
}

static void DrawParameters(VisualParameters pars, float rotationSpeed)
{
    DrawText("VIEW", 10, 522, 20, GOLD);
    DrawText(TextFormat("FOV %.1f [Up/Dn]", pars.fov), 10, 552, 18, WHITE);
    DrawText(TextFormat("Turn %.2f [PgUp/Dn]", rotationSpeed), 10, 578, 18, WHITE);
    DrawText(TextFormat("Strip %d [Q/E]", pars.stripWidth), 10, 604, 18, WHITE);
    DrawText(TextFormat("[T] Wall FX %s", pars.wall.enabled ? "on" : "off"), 10, 630, 18, WHITE);
    DrawText("[Space] Jump", 10, 656, 18, WHITE);
    DrawText("[R] Reset all", 10, 680, 18, LIGHTGRAY);

    const char *skyNames[SKY_MODE_COUNT] = {"[Y] Julia", "[Y] Clouds", "[Y] Ripples", "[Y] Oil"};
    DrawText(skyNames[pars.skyMode], 383, 522, 18, LIGHTGRAY);
    if (pars.editGround)
    {
        GroundParameters ground = pars.ground;
        DrawText("Ground [Tab]", 230, 522, 20, GOLD);
        DrawText(TextFormat("[Z/X] Scale %.2f", ground.scale), 230, 552, 18, WHITE);
        DrawText(TextFormat("[C/V] Contrast %.2f", ground.contrast), 230, 578, 18, WHITE);
        DrawText(TextFormat("[B/N] Speed %.2f", ground.speed), 230, 604, 18, WHITE);
        DrawText(TextFormat("[F/G] Movement %.2f", ground.response), 230, 630, 18, WHITE);
        return;
    }
    DrawText("Sky [Tab]", 230, 522, 20, GOLD);
    if (pars.skyMode == SKY_RIPPLES || pars.skyMode == SKY_OIL)
    {
        DrawText(pars.skyMode == SKY_OIL ? "Tune in oil.rs" : "Tune in ripple.rs",
                 230, 552, 18, WHITE);
        return;
    }
    SkyParameters sky = pars.sky;
    DrawText(TextFormat("[Z/X] Drift %.2f Hz", sky.colorHz), 230, 552, 18, WHITE);
    DrawText(TextFormat(pars.skyMode == SKY_JULIA ? "[C/V] Density %.2f" : "[C/V] Bands %.2f", sky.bands), 230, 578, 18, WHITE);
    DrawText(TextFormat("[B/N] Amplitude %.2f", sky.amplitude), 230, 604, 18, WHITE);
    DrawText(TextFormat("[F/G] Phase %.2f rad", sky.phaseOffset), 230, 630, 18, WHITE);
    DrawText(TextFormat("[H/J] Pulse %.2f Hz", sky.pulseHz), 230, 656, 18, WHITE);
    DrawText(TextFormat("[K/L] Depth %.2f", sky.pulseDepth), 230, 682, 18, WHITE);
}

void DrawFrame(const Map *map, Player player, Composition composition, RenderAssets assets)
{
    BeginDrawing();
    ClearBackground(BLACK);
    int longest = map->width > map->height ? map->width : map->height;
    int tileSize = MAP_PANEL_SIZE / longest;
    float scale = (float)tileSize / TILE_SIZE;
    DrawMap(map, tileSize);
    Draw3DView(map, player, composition, scale, assets);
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
