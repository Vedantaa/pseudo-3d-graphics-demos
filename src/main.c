#include "raylib.h"
#include "frame.h"
#include "renderer/renderer.h"
#include "artwork/scene.h"

int main(int argc, char **argv)
{
    Map map;
    if (!LoadMap(&map, argc > 1 ? argv[1] : "level-maps/terraces.txt"))
        return 1;

    InitWindow(1280, 720, "Visual Experiment");
    SetTargetFPS(60);

    RenderAssets assets = {0};
    if (!LoadRenderAssets(&assets, map.spriteCount > 0))
    {
        CloseWindow();
        return 1;
    }

    Player player = CreatePlayer();
    player.position = (Vector2){(map.spawnX + 0.5f) * TILE_SIZE,
                                (map.spawnY + 0.5f) * TILE_SIZE};
    Composition composition = CreateComposition(ARTWORK_SEED);

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        const PlayerInput input = ReadPlayerInput();
        UpdateFrame(&player, &composition, &map, input, dt);
        DrawFrame(&map, player, composition, assets);
    }

    UnloadRenderAssets(assets);
    CloseWindow();
    return 0;
}
