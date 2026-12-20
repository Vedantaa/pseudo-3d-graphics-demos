#include "../src/player/player.h"
#include <assert.h>
#include <math.h>

int main(void)
{
    Map map = {.width = 7, .height = 7};
    Player start = CreatePlayer();
    PlayerInput walk = {.forward = 1};
    PlayerInput diagonal = {.forward = 1, .strafe = 1};
    PlayerInput sprint = {.forward = 1, .sprint = true};

    Player p = UpdatePlayer(start, walk, &map, 0.1f);
    assert(p.position.x == 271 && p.position.y == 256);
    p = UpdatePlayer(start, diagonal, &map, 0.1f);
    assert(fabsf(hypotf(p.position.x - 256, p.position.y - 256) - 15) < 0.001f);
    p = UpdatePlayer(start, sprint, &map, 0.1f);
    assert(p.position.x == 286);

    p = UpdatePlayer(start, (PlayerInput){.turn = 1}, &map, PI / 4);
    p = UpdatePlayer(p, walk, &map, 0.1f);
    assert(fabsf(p.position.y - 271) < 0.001f);

    // One long frame aiming through an interior wall.
    map.tiles[4][5] = TILE_WALL;
    p = UpdatePlayer(start, sprint, &map, 1);
    assert(p.position.x <= 320 - PLAYER_RADIUS && p.position.x >= 304);

    map.tiles[4][5] = TILE_MAX_HEIGHT;
    p = UpdatePlayer(start, sprint, &map, 1);
    assert(p.position.x <= 320 - PLAYER_RADIUS && p.position.x >= 304);

    // Slide along the outside wall.
    start.position = (Vector2){448 - PLAYER_RADIUS, 200};
    p = UpdatePlayer(start, diagonal, &map, 0.1f);
    assert(p.position.x == start.position.x && p.position.y > 200);

    // Approach the top-left corner of the interior wall.
    start.position = (Vector2){310, 250};
    p = UpdatePlayer(start, walk, &map, 0.04f);
    assert(p.position.x <= 310);
    return 0;
}
