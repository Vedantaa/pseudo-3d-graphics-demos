#include "raylib.h"
#include <math.h>

#include "sources/map/map.h"
#include "sources/mov-params/mov-params.h"
#include "sources/visual-params/visual-params.h"
#include "player/player.h"
#include "renderer/renderer.h"
#include "composition/composition.h"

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
    Composition composition = CreateComposition();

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

        const Vector2 before = player.position;
        const PlayerInput input = ReadPlayerInput();
        player = UpdatePlayer(player, input, &map, dt);

        float distance = hypotf(player.position.x - before.x, player.position.y - before.y);
        composition = AdvanceComposition(composition, dt, distance, player.angle);
        DrawFrame(&map, player, composition, assets);
    }

    UnloadRenderAssets(assets);
    CloseWindow();
    return 0;
}
