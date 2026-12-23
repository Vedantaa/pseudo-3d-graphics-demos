#include "../src/frame.h"
#include <assert.h>

static void CheckControls(void)
{
    Map map = {.width = 8, .height = 8};
    Player player = CreatePlayer();
    Composition initial = CreateComposition(42);
    Composition c = initial;
    c.params.skyMode = SKY_JULIA;
    FrameInput input = {
        .visual = {.scaleOrDrift = 1, .toggleWall = true, .fov = -1},
        .rotationSpeed = 1
    };
    UpdateFrame(&player, &c, &map, input, 0.1f);
    assert(c.params.ground.scale > initial.params.ground.scale);
    assert(c.params.sky.colorHz == initial.params.sky.colorHz);
    assert(c.params.wall.enabled != initial.params.wall.enabled);
    assert(c.params.fov < initial.params.fov);
    assert(player.movement.rotationSpeed > CreateMovementParameters().rotationSpeed);

    // Switch before applying this frame's control direction.
    float scale = c.params.ground.scale;
    input = (FrameInput){.visual = {.switchPanel = true, .scaleOrDrift = 1}};
    UpdateFrame(&player, &c, &map, input, 0.1f);
    assert(c.params.sky.colorHz > initial.params.sky.colorHz);
    assert(c.params.ground.scale == scale);

    // Reset overrides tuning keys but movement still runs.
    input = (FrameInput){.reset = true, .resetSeed = 17, .rotationSpeed = 1,
                         .visual = {.toggleWall = true}, .player = {.forward = 1}};
    float x = player.position.x;
    UpdateFrame(&player, &c, &map, input, 0.1f);
    assert(player.position.x > x);
    assert(player.movement.rotationSpeed == CreateMovementParameters().rotationSpeed);
    assert(c.skySeed == 17 && c.params.editGround);
    assert(c.params.skyMode == initial.params.skyMode);
    assert(c.params.wall.enabled == initial.params.wall.enabled);
    assert(c.params.sky.colorHz == initial.params.sky.colorHz);
    assert(c.params.ground.scale == initial.params.ground.scale);
}

static void CheckTravel(void)
{
    Map map = {.width = 8, .height = 8};
    Player player = CreatePlayer();
    player.position.x = map.width * TILE_SIZE - PLAYER_RADIUS;
    Composition blocked = CreateComposition(7);
    Composition sliding = blocked;
    Composition idle = AdvanceComposition(blocked, 0.1f, 0, 0);
    FrameInput input = {.player = {.forward = 1}};
    UpdateFrame(&player, &blocked, &map, input, 0.1f);
    assert(blocked.groundDrift == idle.groundDrift && blocked.skyDrift == idle.skyDrift);

    Vector2 before = player.position;
    input.player.strafe = 1;
    UpdateFrame(&player, &sliding, &map, input, 0.1f);
    assert(player.position.x == before.x && player.position.y > before.y);
    float travel = player.position.y - before.y;
    Composition expected = AdvanceComposition(CreateComposition(7), 0.1f, travel, 0);
    assert(sliding.groundDrift == expected.groundDrift && sliding.groundDrift > idle.groundDrift);
    assert(sliding.skyDrift == expected.skyDrift && sliding.skyDrift > idle.skyDrift);
}

int main(void)
{
    CheckControls();
    CheckTravel();
    return 0;
}
