#include "raylib.h"
#include "frame.h"
#include "renderer/renderer.h"
#include "artwork/scene.h"

static Music StartBackgroundMusic(void)
{
    Music music = {0};
    if (!DirectoryExists("assets/music"))
        return music;

    FilePathList tracks = LoadDirectoryFilesEx("assets/music", ".ogg;.mp3;.wav;.flac", false);
    if (tracks.count > 0)
    {
        InitAudioDevice();
        if (IsAudioDeviceReady())
        {
            for (unsigned int i = 0; i < tracks.count; i++)
            {
                music = LoadMusicStream(tracks.paths[i]);
                if (IsMusicValid(music))
                {
                    music.looping = true;
                    PlayMusicStream(music);
                    music.looping = true;
                    SetMusicVolume(music, 0.15f);
                    PlayMusicStream(music);
                    break;
                }
            }
        }
    }
    UnloadDirectoryFiles(tracks);
    return music;
}

int main(int argc, char **argv)
{
    Map map;
    if (!LoadMap(&map, argc > 1 ? argv[1] : "level-maps/terraces.txt"))
        return 1;

    InitWindow(1280, 720, "Visual Experiment");
    SetTargetFPS(60);

    RenderAssets assets = {0};
    if (!LoadRenderAssets(&assets, &map))
    {
        CloseWindow();
        return 1;
    }

    Player player = CreatePlayer();
    player.position = (Vector2){(map.spawnX + 0.5f) * TILE_SIZE,
                                (map.spawnY + 0.5f) * TILE_SIZE};
    Composition composition = CreateComposition(ARTWORK_SEED);
    Music music = StartBackgroundMusic();

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        if (IsMusicValid(music))
            UpdateMusicStream(music);

        const PlayerInput input = ReadPlayerInput();
        UpdateFrame(&player, &composition, &map, input, dt);
        DrawFrame(&map, player, composition, assets);
    }

    if (IsMusicValid(music))
        UnloadMusicStream(music);
    if (IsAudioDeviceReady())
        CloseAudioDevice();
    UnloadRenderAssets(assets);
    CloseWindow();
    return 0;
}
