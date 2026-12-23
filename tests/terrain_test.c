#include <stddef.h>
#include "../src/operations/terrain/terrain.h"
#include "../src/player/player.h"
#include <assert.h>
#include <math.h>

static void WalkTerraces(void)
{
    Map map;
    assert(LoadMap(&map, "level-maps/terraces.txt"));
    Player p = CreatePlayer();
    p.position = (Vector2){(map.spawnX + 0.5f) * TILE_SIZE, (map.spawnY + 0.5f) * TILE_SIZE};
    PlayerInput walk = {.forward = 1};
    float tileTime = TILE_SIZE / p.movement.moveSpeed;

    // Cross the puddle and the entire staircase in the default level.
    const char *path = ".~..abcdefghhhgfedcba..~.";
    for (int i = 0; path[i]; i++)
    {
        int level = path[i] == '~' ? -1 : path[i] == '.' ? 0 : path[i] - 'a' + 1;
        int x = map.spawnX + i + 1;
        assert(map.ground[map.spawnY][x] == level);
        assert(GetTile(&map, x, map.spawnY) == TILE_EMPTY);
        p = UpdatePlayer(p, walk, &map, tileTime);
        assert(fabsf(p.position.x - (x + 0.5f) * TILE_SIZE) < 0.01f);
        assert(!p.jump.airborne);
        assert(p.elevation == (level < 0 ? -8 : level * 10));
    }
}

static void CheckEdges(void)
{
    Map map = {.width = 6, .height = 3};
    map.ground[1][2] = -1;
    map.ground[1][4] = 3;
    Player p = CreatePlayer();
    p.position = (Vector2){2 * TILE_SIZE - 1, 96};
    p = UpdatePlayer(p, (PlayerInput){.forward = 1}, &map, 0.02f);
    assert(p.elevation < 0 && p.elevation > -8);
    p = UpdatePlayer(p, (PlayerInput){0}, &map, 0.2f);
    assert(p.elevation == -8);

    // A long sprint cannot climb a steep edge, but can fall off it and land.
    p = UpdatePlayer(p, (PlayerInput){.forward = 1, .sprint = true}, &map, 1);
    assert(p.position.x <= 4 * TILE_SIZE - PLAYER_RADIUS && p.elevation == 0);
    p.position.x = 4.5f * TILE_SIZE;
    p.elevation = 30;
    p = UpdatePlayer(p, (PlayerInput){.forward = -1, .sprint = true}, &map, 1);
    assert(p.position.x < TILE_SIZE && !p.jump.airborne && p.elevation == 0);

    map.width = MAX_MAP_WIDTH;
    float edge = MAX_MAP_WIDTH * TILE_SIZE - PLAYER_RADIUS;
    p.position.x = edge;
    p.movement.moveSpeed = PLAYER_RADIUS;
    p = UpdatePlayer(p, (PlayerInput){.forward = 1}, &map, 1);
    assert(p.position.x == edge);
}

static void CheckStairDrop(void)
{
    Map map = {.width = 6, .height = 3};
    map.ground[1][1] = 8;
    map.ground[1][2] = 6;
    Player p = CreatePlayer();
    p.position = (Vector2){2 * TILE_SIZE - 9, 96};
    p.elevation = 80;
    PlayerInput walk = {.forward = 1};
    Player split = UpdatePlayer(p, walk, &map, 0.03f);
    assert(!split.jump.airborne && split.elevation == 80);
    split = UpdatePlayer(split, walk, &map, 0.09f);
    p = UpdatePlayer(p, walk, &map, 0.12f);
    assert(p.position.x > 2 * TILE_SIZE && p.jump.airborne);
    // At 150 units/s the centre reaches the edge after 0.06 s, leaving 0.06 s to fall.
    assert(fabsf(p.elevation - 78.56f) < 0.001f);
    assert(fabsf(p.jump.velocity + 48) < 0.001f);
    assert(split.jump.airborne && fabsf(split.elevation - p.elevation) < 0.001f);
    assert(fabsf(split.jump.velocity - p.jump.velocity) < 0.001f);

    // Releasing movement and pressing jump in midair cannot interrupt the fall.
    p = UpdatePlayer(p, (PlayerInput){.jump = true}, &map, 0.1f);
    assert(p.jump.airborne && p.jump.velocity < 0);
    assert(p.elevation > 60 && p.elevation < 78.56f);
    p = UpdatePlayer(p, (PlayerInput){0}, &map, 0.2f);
    assert(!p.jump.airborne && p.jump.velocity == 0 && p.elevation == 60);

    // A whole fall within one frame must bring the camera down with the feet.
    map.ground[1][2] = 0;
    p = CreatePlayer();
    p.position = (Vector2){2 * TILE_SIZE - 1, 96};
    p.elevation = 80;
    split = UpdatePlayer(p, walk, &map, 0.25f);
    split = UpdatePlayer(split, walk, &map, 0.25f);
    p = UpdatePlayer(p, walk, &map, 0.5f);
    assert(!p.jump.airborne && p.jump.feet == 0 && p.elevation == 0);
    assert(split.elevation == p.elevation && split.position.x == p.position.x);
}

static void CheckGroundSource(void)
{
    Projection view = {.view = {512, 40, 320, 240}, .distance = 64, .stripWidth = 4};
    Rectangle span = {640, 192, 4, 16};
    Rectangle uv = GroundSource(view, 32, span, 128);
    assert(uv.x == -0.5f && uv.width == 0.0625f);
    assert(uv.y == 0.25f && uv.height == 0.125f);
    uv = GroundSource(view, 32, span, 0);
    assert(uv.x == 0 && uv.y == 0 && uv.width == 0 && uv.height == 0);
}

static void CheckProjection(void)
{
    Projection view = {.view = {0, 0, 320, 240}, .origin = {32, 32}, .distance = 64, .stripWidth = 1};
    Map map = {.width = 6, .height = 1};
    map.ground[0][2] = 1;
    map.tiles[0][3] = TILE_WALL;
    map.ground[0][4] = -1; // Hidden behind the wall
    map.tiles[0][5] = 3;
    GroundSpan spans[240];
    RayLayers walls;
    int count = CastViewRay(&map, view, 0, 0, &walls, spans, NULL, 0, NULL);
    assert(walls.count == 2 && walls.hits[0].distance == 160);
    assert(count == 3);
    assert(spans[0].top == 205); // Flat surface at distance 96
    assert(spans[1].top == 199); // Riser
    assert(spans[2].top == 167); // Tread at distance 160
    assert(spans[0].projectionScale == 128);
    assert(spans[1].projectionScale == 0);
    assert(spans[2].projectionScale == 118);
    assert(ColorIsEqual(spans[2].color, GroundColor(1)));
    Rectangle wall = ProjectWall(view, 0, 1, 160, spans[2].top);
    assert(wall.y + wall.height == spans[2].top);
    Rectangle uv = WallSource(view, wall, 160, 0, 64, 64);
    view.elevation = 10;
    Rectangle raised = ProjectWall(view, 0, 1, 160, 240);
    assert(raised.y == wall.y + 4);
    assert(WallSource(view, raised, 160, 0, 64, 64).y == uv.y);

    // Raising the eye and halving the focal distance changes both dry surfaces.
    Projection wide = view;
    wide.distance = 32;
    count = CastViewRay(&map, wide, 0, 0, &walls, spans, NULL, 0, NULL);
    assert(count == 3 && spans[0].projectionScale == 69 && spans[2].projectionScale == 64);

    // Water changes colour with time while the shoreline stays fixed.
    map.ground[0][2] = -1;
    GroundSpan later[240];
    count = CastViewRay(&map, view, 0, 0, &walls, spans, NULL, 0, NULL);
    int next = CastViewRay(&map, view, 0, AdvanceWater(0, 0.5f), &walls, later, NULL, 0, NULL);
    assert(count > 3 && next > 3);
    assert(spans[0].projectionScale == 138);
    assert(spans[count - 1].top == later[next - 1].top);
    assert(spans[count - 1].top == 175); // Puddle lip reaches the wall base
    bool changed = count != next;
    for (int i = 1; i < count; i++)
    {
        assert(spans[i].projectionScale == 0); // Water and the puddle lip
        assert(spans[i].top < spans[i - 1].top);
        if (!changed && (spans[i].top != later[i].top || !ColorIsEqual(spans[i].color, later[i].color)))
            changed = true;
    }
    assert(changed);
}

int main(void)
{
    WalkTerraces();
    CheckEdges();
    CheckStairDrop();
    CheckGroundSource();
    CheckProjection();
    return 0;
}
