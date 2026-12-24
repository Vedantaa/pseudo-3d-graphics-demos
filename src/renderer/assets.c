#include "renderer.h"
#include "rlgl.h"
#include "../operations/projection/projection.h"
#include "../operations/raycaster/raycaster.h"
#include "../operations/terrain/terrain.h"
#include "../settings/visual.h"
#include <stdlib.h>
#include <string.h>

void UnloadRenderAssets(RenderAssets assets)
{
    if (assets.wallShader.id && assets.wallShader.id != rlGetShaderIdDefault())
        UnloadShader(assets.wallShader);
    if (assets.groundShader.id && assets.groundShader.id != rlGetShaderIdDefault())
        UnloadShader(assets.groundShader);
    if (assets.sky.id) UnloadTexture(assets.sky);
    if (assets.groundShadow.id) UnloadTexture(assets.groundShadow);
    if (assets.wall.id) UnloadTexture(assets.wall);
    if (assets.cat.id) UnloadTexture(assets.cat);
}

// Keep #version first, then make shared signals available to artwork.
static Shader LoadArtworkShader(const char *path, const char *artworkPath)
{
    Shader shader = {0};
    char *code = LoadFileText(path);
    char *parts[] = {LoadFileText("src/operations/shaders/signals.glsl"),
                     LoadFileText(artworkPath)};
    const char *versionEnd = code ? strchr(code, '\n') : NULL;
    if (versionEnd && parts[0] && parts[1])
    {
        size_t versionLength = versionEnd - code + 1;
        size_t size = strlen(code) + 1;
        for (int i = 0; i < 2; i++) size += strlen(parts[i]) + 1;
        char *combined = malloc(size);
        if (combined)
        {
            memcpy(combined, code, versionLength);
            char *cursor = combined + versionLength;
            for (int i = 0; i < 2; i++)
            {
                size_t length = strlen(parts[i]);
                memcpy(cursor, parts[i], length);
                cursor += length;
                *cursor++ = '\n';
            }
            strcpy(cursor, versionEnd + 1);
            shader = LoadShaderFromMemory(NULL, combined);
            free(combined);
        }
    }
    for (int i = 0; i < 2; i++)
        if (parts[i]) UnloadFileText(parts[i]);
    if (code) UnloadFileText(code);
    return shader;
}

static SignalUniforms FindSignalUniforms(Shader shader)
{
    return (SignalUniforms){
        GetShaderLocation(shader, "artworkMotion"),
        GetShaderLocation(shader, "artworkElevation"),
        GetShaderLocation(shader, "artworkSeed")
    };
}

static Texture2D LoadSkyTexture(int width, int height, TextureFilter filter)
{
    Image image = GenImageColor(width, height, BLACK);
    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    if (texture.id) SetTextureFilter(texture, filter);
    return texture;
}

// The map and sunlight are fixed. Bake shadow coverage once at sub-tile resolution.
static Texture2D LoadGroundShadow(const Map *map)
{
    const int samplesPerTile = 16;
    const float sampleSpacing = (float)TILE_SIZE / samplesPerTile;
    const float edgeHeight = 0.18f; // In tile widths, like WallShadowHeight.
    int width = map->width * samplesPerTile;
    int height = map->height * samplesPerTile;
    unsigned char *pixels = malloc((size_t)width * height);
    if (!pixels) return (Texture2D){0};
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            Vector2 point = {(x + 0.5f) * sampleSpacing, (y + 0.5f) * sampleSpacing};
            float elevation = GroundHeight(map, point) / TILE_SIZE;
            float depth = WallShadowHeight(map, point) - (elevation > 0.0f ? elevation : 0.0f);
            float coverage = depth <= 0.0f ? 0.0f : depth >= edgeHeight ? 1.0f : depth / edgeHeight;
            pixels[y * width + x] = (unsigned char)(coverage * 255.0f);
        }
    }
    Image image = {pixels, width, height, 1, PIXELFORMAT_UNCOMPRESSED_GRAYSCALE};
    Texture2D texture = LoadTextureFromImage(image);
    free(pixels);
    if (texture.id)
    {
        SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(texture, TEXTURE_WRAP_CLAMP);
    }
    return texture;
}

bool LoadRenderAssets(RenderAssets *assets, const Map *map)
{
    const char *path = "src/operations/shaders/wall.fs";
    RenderAssets a = {0};
    if (map->spriteCount > 0)
    {
        Image sprite = LoadImage("assets/sprites/cat-eff.png");
        if (!sprite.data) return false;
        // Keep the bottom visible row on the floor even with transparent padding.
        Rectangle content = GetImageAlphaBorder(sprite, 0.0f);
        int bottom = (int)(content.y + content.height);
        if (bottom > 0 && bottom < sprite.height)
            ImageCrop(&sprite, (Rectangle){0, 0, sprite.width, bottom});
        a.cat = LoadTextureFromImage(sprite);
        UnloadImage(sprite);
        if (!a.cat.id) return false;
    }

    a.wall = LoadTexture("assets/walls/wall.png");
    if (!a.wall.id)
    {
        UnloadRenderAssets(a);
        return false;
    }
    SetTextureWrap(a.wall, TEXTURE_WRAP_REPEAT);

    // Raylib can fall back to its default shader if compilation fails.
    a.wallShader = LoadArtworkShader(path, "src/artwork/wall.glsl");
    if (!IsShaderValid(a.wallShader) || a.wallShader.id == rlGetShaderIdDefault())
    {
        TraceLog(LOG_ERROR, "Could not load %s", path);
        UnloadRenderAssets(a);
        return false;
    }
    a.wallSignals = FindSignalUniforms(a.wallShader);
    a.enabledLoc = GetShaderLocation(a.wallShader, "effectsEnabled");
    a.distortionLoc = GetShaderLocation(a.wallShader, "distortion");
    a.wavesLoc = GetShaderLocation(a.wallShader, "waves");
    a.solarisationLoc = GetShaderLocation(a.wallShader, "solarisation");
    a.wallShadowRange = WallHeightTiles() * TILE_MAX_HEIGHT;
    const float wallGeometry[] = {EyeHeightTiles(), a.wallShadowRange};
    SetShaderValue(a.wallShader, GetShaderLocation(a.wallShader, "wallGeometry"),
                   wallGeometry, SHADER_UNIFORM_VEC2);
    path = "src/operations/shaders/ground.fs";
    a.groundShader = LoadArtworkShader(path, "src/artwork/ground.glsl");
    if (!IsShaderValid(a.groundShader) || a.groundShader.id == rlGetShaderIdDefault())
    {
        TraceLog(LOG_ERROR, "Could not load %s", path);
        UnloadRenderAssets(a);
        return false;
    }
    a.groundSignals = FindSignalUniforms(a.groundShader);
    a.cameraLoc = GetShaderLocation(a.groundShader, "camera");
    a.groundLoc = GetShaderLocation(a.groundShader, "ground");
    const float mapSize[] = {(float)map->width, (float)map->height};
    SetShaderValue(a.groundShader, GetShaderLocation(a.groundShader, "shadowMapSize"),
                   mapSize, SHADER_UNIFORM_VEC2);

    a.sky = LoadSkyTexture(SKY_TEXTURE_WIDTH, SKY_TEXTURE_HEIGHT, TEXTURE_FILTER_POINT);
    a.groundShadow = LoadGroundShadow(map);
    if (!a.sky.id || !a.groundShadow.id)
    {
        UnloadRenderAssets(a);
        return false;
    }
    *assets = a;
    return true;
}
