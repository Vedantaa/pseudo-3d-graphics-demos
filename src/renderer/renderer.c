#include "renderer.h"
#include "../operations/sky/sky.h"
#include "../operations/terrain/terrain.h"
#include "../operations/projection/projection.h"
#include "../operations/raycaster/raycaster.h"
#include "../operations/sky/sky.h"
#include "../operations/sprite/sprite.h"
#include "../operations/wall/wall.h"
#include <math.h>

static void SetArtworkSignals(Shader shader, SignalUniforms locations, Signals signals)
{
    const float motion[] = {(float)signals.time, (float)signals.distance, signals.speed, signals.heading};
    const float elevation[] = {signals.height, signals.verticalSpeed, signals.pulse};
    const int seed = (int32_t)signals.seed;
    if (locations.motion >= 0)
        SetShaderValue(shader, locations.motion, motion, SHADER_UNIFORM_VEC4);
    if (locations.elevation >= 0)
        SetShaderValue(shader, locations.elevation, elevation, SHADER_UNIFORM_VEC3);
    if (locations.seed >= 0)
        SetShaderValue(shader, locations.seed, &seed, SHADER_UNIFORM_INT);
}

static void BeginWallShader(RenderAssets assets, WallParameters wall, Signals signals)
{
    Shader shader = assets.wallShader;
    int enabled = wall.enabled;
    SetShaderValue(shader, assets.enabledLoc, &enabled, SHADER_UNIFORM_INT);
    SetShaderValue(shader, assets.distortionLoc, &wall.distortion, SHADER_UNIFORM_FLOAT);
    SetShaderValue(shader, assets.wavesLoc, &wall.waves, SHADER_UNIFORM_FLOAT);
    SetShaderValue(shader, assets.solarisationLoc, &wall.solarisation, SHADER_UNIFORM_FLOAT);
    SetArtworkSignals(shader, assets.wallSignals, signals);
    BeginShaderMode(shader);
}

typedef struct
{
    float angle;
    float wallDepth;
    int groundClipRow;
    int spriteClipRows[MAX_SPRITES];
    RayLayers layers;
} ViewColumn;

static void DrawSprites(Projection projection, Texture2D texture, const ProjectedSprite *visible,
                        int count, const ViewColumn *columns, int numRays)
{
    Vector2 imageSize = {texture.width, texture.height};
    for (int i = 0; i < count; i++)
    {
        Rectangle bounds = visible[i].bounds;
        for (int ray = 0; ray < numRays; ray++)
        {
            float x = projection.view.x + ray * projection.stripWidth;
            if (x >= bounds.x + bounds.width) break;
            SpriteStrip strip = ClipSprite(visible[i], imageSize, x,
                                           projection.stripWidth, columns[ray].wallDepth,
                                           columns[ray].spriteClipRows[i]);
            if (strip.dst.width > 0)
                DrawTexturePro(texture, strip.src, strip.dst, (Vector2){0}, 0, WHITE);
        }
    }
}

static void DrawSky(Signals signals, Texture2D texture, Projection projection)
{
    Color pixels[texture.height * texture.width];
    PaintSky(signals, projection, pixels, texture.width, texture.height);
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
    SetArtworkSignals(assets.groundShader, assets.groundSignals, composition.signals);
    BeginShaderMode(assets.groundShader);
}

static int DrawGround(const Map *map, Projection view, int strip, float angle,
                      float phase, ViewColumn *column, const ProjectedSprite *sprites,
                      int spriteCount, Texture2D groundShadow)
{
    GroundSpan spans[(int)view.view.height];
    int count = CastViewRay(map, view, angle, phase, &column->layers, spans,
                            sprites, spriteCount, column->spriteClipRows);
    int bottom = view.view.y + view.view.height;
    int x = view.view.x + strip * view.stripWidth;
    for (int j = 0; j < count; j++)
    {
        Rectangle dest = {x, spans[j].top, view.stripWidth, bottom - spans[j].top};
        Rectangle uv = GroundSource(view, strip, dest, spans[j].projectionScale);
        // DrawTexturePro normalizes its source rectangle. Preserve the encoded
        // ray slope and inverse depth while binding the shadow texture.
        Rectangle source = {uv.x * groundShadow.width, uv.y * groundShadow.height,
                            uv.width * groundShadow.width, uv.height * groundShadow.height};
        DrawTexturePro(groundShadow, source, dest, (Vector2){0}, 0, spans[j].color);
        bottom = spans[j].top;
    }
    return bottom;
}

static void DrawWallColumn(const Map *map, Projection projection, int strip,
                           ViewColumn *column, RenderAssets assets)
{
    float clipBottom = column->groundClipRow;
    column->wallDepth = INFINITY;
    for (int j = 0; j < column->layers.count && clipBottom > 0; j++)
    {
        const RayHit *hit = &column->layers.hits[j];
        float depth = PerpendicularDepth(hit->distance, column->angle, projection.angle);
        if (j == 0) column->wallDepth = depth;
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

static void Draw3DView(const Map *map, Player player, Composition composition, RenderAssets assets,
                       int viewWidth, int viewHeight)
{
    const Projection projection = {
        .view = {0, 0, viewWidth, viewHeight},
        .origin = player.position,
        .angle = player.angle,
        .elevation = player.elevation,
        .distance = ProjectionDistance(viewWidth, composition.params.fov),
        .stripWidth = composition.params.stripWidth
    };
    const int numRays = (viewWidth + projection.stripWidth - 1) / projection.stripWidth;
    DrawSky(composition.signals, assets.sky, projection);

    BeginGroundShader(assets, projection, composition);
    ProjectedSprite sprites[MAX_SPRITES];
    Vector2 imageSize = {assets.cat.width, assets.cat.height};
    int spriteCount = assets.cat.id ? ProjectSprites(map, projection, imageSize, sprites) : 0;
    ViewColumn columns[numRays];
    for (int i = 0; i < numRays; i++)
    {
        columns[i].angle = RayAngle(projection, i);
        columns[i].groundClipRow = DrawGround(map, projection, i, columns[i].angle,
                                              composition.waterPhase, &columns[i], sprites, spriteCount,
                                              assets.groundShadow);
    }

    EndShaderMode();
    BeginWallShader(assets, composition.params.wall, composition.signals);
    for (int i = 0; i < numRays; i++)
        DrawWallColumn(map, projection, i, &columns[i], assets);

    EndShaderMode();

    DrawSprites(projection, assets.cat, sprites, spriteCount, columns, numRays);
}

void DrawFrame(const Map *map, Player player, Composition composition, RenderAssets assets)
{
    BeginDrawing();
    ClearBackground(BLACK);
    Draw3DView(map, player, composition, assets, GetScreenWidth(), GetScreenHeight());
    EndDrawing();
}
