#include "raylib.h"
#include "rlgl.h"
#include <stddef.h>

#include "sources/map/map.h"
#include "sources/mov-params/mov-params.h"
#include "sources/visual-params/visual-params.h"
#include "player/player.h"
#include "renderer/renderer.h"
#include "composition/composition.h"

int main(int argc, char **argv)
{
    Map map;
    if (!LoadMap(&map, argc > 1 ? argv[1] : "level-maps/skyline.txt"))
        return 1;

    InitWindow(1280, 720, "Visual Experiment");
    SetTargetFPS(60);

    Texture2D cat = {0};
    if (map.spriteCount)
    {
        cat = LoadTexture("assets/sprites/cat-eff.png");
        if (!cat.id)
        {
            CloseWindow();
            return 1;
        }
    }

    Player player = CreatePlayer();
    player.position = (Vector2){(map.spawnX + 0.5f) * TILE_SIZE,
                                (map.spawnY + 0.5f) * TILE_SIZE};
    Composition composition = CreateComposition();

    Texture2D wall = LoadTexture("assets/walls/wall.png");
    if (!wall.id)
    {
        if (cat.id) UnloadTexture(cat);
        CloseWindow();
        return 1;
    }
    SetTextureWrap(wall, TEXTURE_WRAP_REPEAT);
    RenderAssets assets = {cat, wall, LoadShader(NULL, "shaders/wall.fs")};

    // Raylib can fall back to its default shader if compilation fails.
    if (!IsShaderValid(assets.wallShader) || assets.wallShader.id == rlGetShaderIdDefault())
    {
        TraceLog(LOG_ERROR, "Could not load shaders/wall.fs");
        UnloadTexture(wall);
        if (cat.id) UnloadTexture(cat);
        CloseWindow();
        return 1;
    }

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        if (IsKeyPressed(KEY_R))
        {
            composition = CreateComposition();
            player.movement = CreateMovementParameters();
        }
        else
        {
            composition.params = UpdateVisualParameters(composition.params, dt);
            player.movement = UpdateMovementParameters(player.movement, dt);
        }

        composition = AdvanceComposition(composition, dt);
        const PlayerInput input = ReadPlayerInput();
        player = UpdatePlayer(player, input, &map, dt);

        DrawFrame(&map, player, composition, assets);
    }

    UnloadShader(assets.wallShader);
    UnloadTexture(wall);
    if (cat.id) UnloadTexture(cat);
    CloseWindow();
    return 0;
}
