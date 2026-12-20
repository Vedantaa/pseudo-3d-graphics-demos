#include "raylib.h"

#include "input/input.h"
#include "map/map.h"
#include "pars/pars.h"
#include "player/player.h"
#include "renderer/renderer.h"

int main(int argc, char **argv)
{
    Map map;
    if (!LoadMap(&map, argc > 1 ? argv[1] : "level-maps/level_70x70.txt"))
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
    Parameters pars = CreateParameters();

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        pars = UpdateParameters(pars, dt);
        pars.sky = AdvanceSky(pars.sky, dt);

        const PlayerInput input = ReadPlayerInput();
        player = UpdatePlayer(player, input, &map, pars.rotationSpeed, dt);

        DrawFrame(&map, player, pars, cat);
    }

    if (cat.id) UnloadTexture(cat);
    CloseWindow();
    return 0;
}
