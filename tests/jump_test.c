#include "../src/player/player.h"
#include <assert.h>
#include <math.h>

static Player At(float x)
{
    Player p = CreatePlayer();
    p.position = (Vector2){x, 96};
    return p;
}

static void CheckArc(void)
{
    Map map = {.width = 8, .height = 3};
    PlayerInput jump = {.jump = true};
    Player p = UpdatePlayer(At(96), jump, &map, 0);
    assert(!p.jump.airborne);
    p = UpdatePlayer(p, jump, &map, 0.15f);
    assert(p.jump.airborne && p.jump.velocity > 0 && fabsf(p.elevation - 27) < 0.001f);
    // Pressing jump on the way up cannot restart the arc.
    p = UpdatePlayer(p, jump, &map, 0.15f);
    assert(fabsf(p.jump.velocity) < 0.001f && fabsf(p.elevation - 36) < 0.001f);
    p = UpdatePlayer(p, jump, &map, 0.15f);
    assert(p.jump.velocity < 0 && fabsf(p.elevation - 27) < 0.001f);
    p = UpdatePlayer(p, (PlayerInput){0}, &map, 0.16f);
    assert(!p.jump.airborne && p.elevation == 0 && p.jump.velocity == 0);
    p = UpdatePlayer(p, jump, &map, 0.1f);
    assert(p.jump.airborne);

    // From the highest landing, the eye stays below a standard wall.
    map.ground[1][1] = 8;
    p = At(96);
    p.elevation = 80;
    p = UpdatePlayer(p, jump, &map, 0.3f);
    assert(fabsf(p.elevation - 116) < 0.001f && p.elevation < 2 * TILE_SIZE);
    p = UpdatePlayer(p, (PlayerInput){0}, &map, 1);
    assert(!p.jump.airborne && p.elevation == 80);
}

static void CheckLandings(void)
{
    Map map = {.width = 8, .height = 3};
    PlayerInput run = {.forward = 1, .jump = true};
    map.ground[1][2] = 3;
    Player p = UpdatePlayer(At(96), run, &map, 0.5f);
    assert(!p.jump.airborne && p.elevation == 30);
    assert(p.position.x > 128 && p.position.x < 192);

    // Jump down from a steep edge. The floor drops, the arc stays continuous.
    p = At(160);
    p.elevation = 30;
    p = UpdatePlayer(p, run, &map, 0.3f);
    assert(p.position.x > 192 && fabsf(p.elevation - 66) < 0.001f);
    p = UpdatePlayer(p, (PlayerInput){0}, &map, 0.5f);
    assert(!p.jump.airborne && p.elevation == 0);

    map.ground[1][2] = -1;
    p = UpdatePlayer(At(80), run, &map, 0.61f);
    assert(p.jump.airborne && p.elevation < 0 && p.elevation > -8);
    p = UpdatePlayer(p, (PlayerInput){0}, &map, 0.1f);
    assert(!p.jump.airborne && p.elevation == -8);
    p = UpdatePlayer(p, (PlayerInput){.jump = true}, &map, 0.3f);
    assert(fabsf(p.elevation - 28) < 0.001f);
}

static void CheckObstacles(void)
{
    Map map = {.width = 8, .height = 3};
    PlayerInput sprint = {.forward = 1, .sprint = true, .jump = true};
    map.ground[1][2] = 4;
    Player p = UpdatePlayer(At(96), sprint, &map, 1);
    assert(p.position.x <= 128 - PLAYER_RADIUS && !p.jump.airborne);
    map.ground[1][2] = 0;
    map.tiles[1][2] = TILE_WALL;
    p = UpdatePlayer(At(96), sprint, &map, 1);
    assert(p.position.x <= 128 - PLAYER_RADIUS && p.elevation == 0);

    // Land just inside a ledge with the player's radius crossing its edge.
    map.tiles[1][2] = TILE_EMPTY;
    map.ground[1][2] = 3;
    p = UpdatePlayer(At(160), (PlayerInput){.jump = true, .forward = 1}, &map, 0.24f);
    p = UpdatePlayer(p, (PlayerInput){0}, &map, 1);
    assert(fabsf(p.position.x - 196) < 0.001f && p.elevation == 0);
    p = UpdatePlayer(p, (PlayerInput){.forward = -1}, &map, 0.02f);
    assert(fabsf(p.position.x - 196) < 0.001f);
    p = UpdatePlayer(p, (PlayerInput){.forward = 1}, &map, 0.02f);
    assert(p.position.x > 196);
}

static void CheckFrameTiming(void)
{
    Map map = {.width = 8, .height = 3};
    map.ground[1][3] = -1;
    Player p = At(96);
    for (int frame = 0; frame < 36; frame++)
    {
        PlayerInput sprint = {.forward = 1, .sprint = true, .jump = frame == 0};
        p = UpdatePlayer(p, sprint, &map, 1.0f / 60);
        if (frame < 35) assert(p.jump.airborne && p.elevation > 0);
    }
    assert(!p.jump.airborne && p.elevation == 0 && p.position.x == 276);

    // Just after walking down, the camera is still above the launch point.
    map.ground[1][1] = 1;
    p = At(127.9f);
    p.elevation = 10;
    PlayerInput walk = {.forward = 1};
    p = UpdatePlayer(p, walk, &map, 0.002f);
    float before = p.elevation;
    assert(!p.jump.airborne && before > 9 && before < 10);
    p = UpdatePlayer(p, (PlayerInput){.jump = true}, &map, 0.01f);
    assert(p.elevation > before && fabsf(p.jump.feet - 2.36f) < 0.001f);

    // The feet pass below the ledge before the centre crosses x = 128.
    map.ground[1][1] = 0;
    map.ground[1][2] = 3;
    p = UpdatePlayer(At(126.5f), (PlayerInput){.jump = true}, &map, 0.42f);
    Player single = UpdatePlayer(p, walk, &map, 0.016f);
    Player split = UpdatePlayer(p, walk, &map, 0.004f);
    split = UpdatePlayer(split, walk, &map, 0.012f);
    assert(single.position.x < 128 && split.position.x < 128);
    assert(single.jump.airborne && split.jump.airborne);
    assert(fabsf(single.jump.feet - split.jump.feet) < 0.001f);
}

int main(void)
{
    CheckArc();
    CheckFrameTiming();
    CheckLandings();
    CheckObstacles();
    return 0;
}
