#include "../src/operations/wall/wall.h"
#include "../src/composition/composition.h"
#include <assert.h>

static void CheckDrift(void)
{
    Composition start = CreateComposition(0);
    assert(start.params.ground.scale > 0 && start.params.ground.contrast > 0);
    GroundParameters high = AdjustGround(start.params.ground, 1, 1, 1, 1, 100);
    assert(high.scale == 12 && high.contrast == 2 && high.speed == 3 && high.response == 3);
    GroundParameters low = AdjustGround(high, -1, -1, -1, -1, 100);
    assert(low.scale == 0.25f && low.contrast == 0 && low.speed == 0 && low.response == 0);
    Composition idle = AdvanceComposition(start, 0.1f, 0, 0);
    Composition walking = AdvanceComposition(start, 0.1f, 15, 0);
    assert(idle.groundDrift > start.groundDrift && walking.groundDrift > idle.groundDrift);
    assert(idle.skyDrift > start.skyDrift && walking.skyDrift > idle.skyDrift);

    Composition paused = AdvanceComposition(walking, 0, 15, 0);
    assert(paused.groundDrift == walking.groundDrift && paused.skyDrift == walking.skyDrift);
    paused = AdvanceComposition(walking, -0.1f, 15, 0);
    assert(paused.groundDrift == walking.groundDrift && paused.skyDrift == walking.skyDrift);

    // The ground's travel response and idle speed can be disabled independently.
    Composition noResponse = start;
    noResponse.params.ground.response = 0;
    assert(AdvanceComposition(noResponse, 0.1f, 15, 0).groundDrift == idle.groundDrift);
    start.params.ground.speed = 0;
    assert(AdvanceComposition(start, 0.1f, 0, 0).groundDrift == start.groundDrift);
    assert(AdvanceComposition(start, 0.1f, 15, 0).groundDrift > start.groundDrift);
}

int main(void)
{
    CheckDrift();
    WallParameters wall = CreateComposition(0).params.wall;
    assert(wall.enabled);
    assert(wall.distortion == 0.025f && wall.waves == 1.0f && wall.solarisation == 3.0f);

    Color close = CalculateWallColor(0);
    Color far = CalculateWallColor(192);

    assert(close.r == SKYBLUE.r);
    assert(close.g == SKYBLUE.g);
    assert(close.b == SKYBLUE.b);

    // Toward maroon, red increases while green and blue decrease.
    assert(close.r < far.r && far.r < MAROON.r);
    assert(close.g > far.g && far.g > MAROON.g);
    assert(close.b > far.b && far.b > MAROON.b);
    assert(close.a == 255 && far.a == 255);
    return 0;
}
