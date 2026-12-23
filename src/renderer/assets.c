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

    // The soft cloud field needs fewer samples than the foreground.
    Image sky = GenImageColor(SKY_TEXTURE_WIDTH, SKY_TEXTURE_HEIGHT, BLACK);
    a.sky = LoadTextureFromImage(sky);
    UnloadImage(sky);
    if (!a.sky.id)
    {
        UnloadRenderAssets(a);
        return false;
    }
    SetTextureFilter(a.sky, TEXTURE_FILTER_BILINEAR);
    *assets = a;
    return true;
}
