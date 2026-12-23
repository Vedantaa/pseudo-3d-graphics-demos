#include "renderer.h"
#include "rlgl.h"
#include "../operations/projection/projection.h"
#include "../operations/raycaster/raycaster.h"
#include "../tuning/visual.h"
#include <stdlib.h>
#include <string.h>

void UnloadRenderAssets(RenderAssets assets)
{
    if (assets.wallShader.id && assets.wallShader.id != rlGetShaderIdDefault())
        UnloadShader(assets.wallShader);
    if (assets.groundShader.id && assets.groundShader.id != rlGetShaderIdDefault())
        UnloadShader(assets.groundShader);
    if (assets.rippleSky.id) UnloadTexture(assets.rippleSky);
    if (assets.sky.id) UnloadTexture(assets.sky);
    if (assets.wall.id) UnloadTexture(assets.wall);
    if (assets.cat.id) UnloadTexture(assets.cat);
}

// GLSL requires the version directive before the tuning declarations.
static Shader LoadTunedShader(const char *path, const char *paramsPath)
{
    Shader shader = {0};
    char *code = LoadFileText(path);
    char *params = LoadFileText(paramsPath);
    const char *versionEnd = code ? strchr(code, '\n') : NULL;
    if (versionEnd && params)
    {
        size_t versionLength = versionEnd - code + 1;
        size_t paramsLength = strlen(params);
        size_t bodyLength = strlen(versionEnd + 1);
        char *combined = malloc(versionLength + paramsLength + bodyLength + 2);
        if (combined)
        {
            memcpy(combined, code, versionLength);
            memcpy(combined + versionLength, params, paramsLength);
            combined[versionLength + paramsLength] = '\n';
            memcpy(combined + versionLength + paramsLength + 1, versionEnd + 1, bodyLength + 1);
            shader = LoadShaderFromMemory(NULL, combined);
            free(combined);
        }
    }
    if (params) UnloadFileText(params);
    if (code) UnloadFileText(code);
    return shader;
}

static Texture2D LoadSkyTexture(int width, int height, TextureFilter filter)
{
    Image image = GenImageColor(width, height, BLACK);
    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    if (texture.id) SetTextureFilter(texture, filter);
    return texture;
}

bool LoadRenderAssets(RenderAssets *assets, bool hasSprites)
{
    const char *path = "src/operations/shaders/wall.fs";
    RenderAssets a = {0};
    if (hasSprites)
    {
        a.cat = LoadTexture("assets/sprites/cat-eff.png");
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
    a.wallShader = LoadTunedShader(path, "src/tuning/wall.glsl");
    if (!IsShaderValid(a.wallShader) || a.wallShader.id == rlGetShaderIdDefault())
    {
        TraceLog(LOG_ERROR, "Could not load %s", path);
        UnloadRenderAssets(a);
        return false;
    }
    a.enabledLoc = GetShaderLocation(a.wallShader, "effectsEnabled");
    a.distortionLoc = GetShaderLocation(a.wallShader, "distortion");
    a.wavesLoc = GetShaderLocation(a.wallShader, "waves");
    a.solarisationLoc = GetShaderLocation(a.wallShader, "solarisation");
    a.wallShadowRange = WallHeightTiles() * TILE_MAX_HEIGHT;
    const float wallGeometry[] = {EyeHeightTiles(), a.wallShadowRange};
    SetShaderValue(a.wallShader, GetShaderLocation(a.wallShader, "wallGeometry"),
                   wallGeometry, SHADER_UNIFORM_VEC2);
    path = "src/operations/shaders/ground.fs";
    a.groundShader = LoadTunedShader(path, "src/tuning/ground.glsl");
    if (!IsShaderValid(a.groundShader) || a.groundShader.id == rlGetShaderIdDefault())
    {
        TraceLog(LOG_ERROR, "Could not load %s", path);
        UnloadRenderAssets(a);
        return false;
    }
    a.cameraLoc = GetShaderLocation(a.groundShader, "camera");
    a.groundLoc = GetShaderLocation(a.groundShader, "ground");

    a.sky = LoadSkyTexture(SKY_TEXTURE_WIDTH, SKY_TEXTURE_HEIGHT, TEXTURE_FILTER_BILINEAR);
    a.rippleSky = LoadSkyTexture(RIPPLE_TEXTURE_WIDTH, RIPPLE_TEXTURE_HEIGHT, TEXTURE_FILTER_POINT);
    if (!a.sky.id || !a.rippleSky.id)
    {
        UnloadRenderAssets(a);
        return false;
    }
    *assets = a;
    return true;
}
