#include "../src/frame.h"
#include <assert.h>
#include <math.h>

static void CheckSignals(void)
{
    Map map = {.width = 8, .height = 8};
    Player player = CreatePlayer();
    Composition c = CreateComposition(42);
    UpdateFrame(&player, &c, &map, (PlayerInput){.turn = 1, .jump = true}, 0.1f);

    assert(fabs(c.signals.time - 0.1) < 0.00001);
    assert(c.signals.seed == 42);
    assert(c.signals.speed == 0 && c.signals.distance == 0);
    assert(c.signals.heading == player.angle && player.angle > 0);
    assert(c.signals.height == player.elevation && player.elevation > 0);
    assert(fabsf(c.signals.verticalSpeed * 0.1f - player.elevation) < 0.00001f);
    assert(c.signals.pulse >= 0 && c.signals.pulse <= 1);

    Composition paused = c;
    UpdateFrame(&player, &c, &map, (PlayerInput){0}, 0);
    assert(c.signals.time == paused.signals.time);
    assert(c.signals.distance == paused.signals.distance);
    assert(c.signals.speed == 0 && c.signals.verticalSpeed == 0);
}

static void CheckTravel(void)
{
    Map map = {.width = 8, .height = 8};
    Player player = CreatePlayer();
    player.position.x = map.width * TILE_SIZE - PLAYER_RADIUS;
    Composition blocked = CreateComposition(7);
    Composition sliding = blocked;
    Composition idle = AdvanceComposition(blocked, 0.1f, 0, 0, 0);
    PlayerInput input = {.forward = 1};
    UpdateFrame(&player, &blocked, &map, input, 0.1f);
    assert(blocked.groundDrift == idle.groundDrift && blocked.skyDrift == idle.skyDrift);
    assert(blocked.signals.distance == 0 && blocked.signals.speed == 0);

    Vector2 before = player.position;
    input.strafe = 1;
    UpdateFrame(&player, &sliding, &map, input, 0.1f);
    assert(player.position.x == before.x && player.position.y > before.y);
    float travel = player.position.y - before.y;
    Composition expected = AdvanceComposition(CreateComposition(7), 0.1f, travel, 0, 0);
    assert(sliding.groundDrift == expected.groundDrift && sliding.groundDrift > idle.groundDrift);
    assert(sliding.skyDrift == expected.skyDrift && sliding.skyDrift > idle.skyDrift);
    assert(sliding.signals.distance == travel && sliding.signals.speed == travel / 0.1f);

    UpdateFrame(&player, &sliding, &map, input, 0.1f);
    assert(sliding.signals.distance > travel);
}

int main(void)
{
    CheckSignals();
    CheckTravel();
    return 0;
}
