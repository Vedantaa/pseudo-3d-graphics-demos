#include "../src/composition/composition.h"
#include "../src/operations/sky/sky.h"
#include "../src/sources/map/map.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>

static int Difference(Sky a, Sky b)
{
    int sum = 0;
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 16; x++)
        {
            float u = (x + 0.5f) / 16;
            float v = (y + 0.5f) / 8;
            Color first = SkyColor(a, u, v);
            Color second = SkyColor(b, u, v);
            assert(first.a == 255);
            if (!a.julia) assert(abs(first.r - first.b) <= 12);
            sum += abs(first.g - second.g);
        }
    }
    return sum;
}

static void CheckClouds(void)
{
    Composition initial = CreateComposition(12345);
    initial.params.juliaSky = false;
    Sky start = ComposeSky(initial);
    Sky other = start;
    other.seed++;
    assert(Difference(start, other) > 128);
    Sky idle = ComposeSky(AdvanceComposition(initial, 1, 0, 0));
    Sky walk = ComposeSky(AdvanceComposition(initial, 1, TILE_SIZE, 0));
    Sky turn = ComposeSky(AdvanceComposition(initial, 1, 0, PI / 2));
    Sky loop = ComposeSky(AdvanceComposition(initial, 1, 0, 2 * PI));
    assert(Difference(start, start) == 0);
    assert(Difference(start, idle) > 128);
    assert(Difference(idle, walk) > 128);
    assert(Difference(idle, turn) > 128);
    assert(Difference(idle, loop) <= 2);

    // Independent of the repeating colour signal, cloud shapes keep evolving.
    Sky later = start;
    later.drift = AdvanceSkyDrift(start.drift, 0.1f, 10, 0);
    assert(Difference(start, later) > 128);
    Composition split = AdvanceComposition(initial, 0.5f, TILE_SIZE / 2, 0);
    split = AdvanceComposition(split, 0.5f, TILE_SIZE / 2, 0);
    assert(fabsf(ComposeSky(split).drift - walk.drift) < 0.0001f);
    assert(AdvanceSkyDrift(walk.drift, 1, 0, TILE_SIZE) == walk.drift);
}

static void CheckJulia(void)
{
    Composition initial = CreateComposition(7);
    initial.params.juliaSky = true;
    Sky start = ComposeSky(initial);
    assert(start.julia);
    Sky idle = ComposeSky(AdvanceComposition(initial, 1, 0, 0));
    Sky walk = ComposeSky(AdvanceComposition(initial, 1, TILE_SIZE, 0));
    Sky turn = ComposeSky(AdvanceComposition(initial, 1, 0, PI / 4));
    Sky loop = ComposeSky(AdvanceComposition(initial, 1, 0, 2 * PI));
    assert(Difference(start, idle) > 128);
    assert(Difference(idle, walk) > 128);
    assert(Difference(idle, turn) > 128);
    assert(Difference(idle, loop) == 0);
    VisualInput toggle = {.toggleSky = true};
    initial.params = UpdateVisualParameters(initial.params, toggle, 0);
    assert(!ComposeSky(initial).julia);
    initial.params = UpdateVisualParameters(initial.params, toggle, 0);
    assert(Difference(start, ComposeSky(initial)) == 0);
}

static void CheckTuning(void)
{
    SkyParameters sky = AdjustSky(SkyDefaults(), (SkyParameters){1, 1, 1, 1, 1, 1}, 100);
    assert(sky.colorHz == 1 && sky.bands == 8 && sky.amplitude == 1);
    assert(sky.pulseHz == 1 && sky.pulseDepth == 1 && sky.phaseOffset == 2 * PI);
    sky = AdjustSky(sky, (SkyParameters){-1, -1, -1, -1, -1, -1}, 100);
    assert(sky.colorHz == -1 && sky.bands == 0 && sky.amplitude == 0);
    assert(sky.pulseHz == 0 && sky.pulseDepth == 0 && sky.phaseOffset == 0);
}

int main(void)
{
    CheckTuning();
    CheckClouds();
    CheckJulia();
    Composition v = CreateComposition(0);
    v.params.sky = (SkyParameters){.colorHz = 0.25f, .amplitude = 1, .bands = 1};
    v = AdvanceComposition(v, 1, 0, 0);
    v.params.sky.colorHz = -0.25f;
    v = AdvanceComposition(v, 1, 0, 0);
    assert(fabsf(v.colorPhase) < 0.0001f);
    assert(fabsf(ComposeSky(v).drift) < 0.0001f);

    v.params.sky = (SkyParameters){.pulseHz = 0.25f, .pulseDepth = 0.5f};
    assert(SkyColor(ComposeSky(v), 0, 0).r == 127);
    v = AdvanceComposition(v, 2, 0, 0);
    Color dim = SkyColor(ComposeSky(v), 0, 1);
    assert(dim.r == 63 && dim.g == dim.r && dim.b == dim.r);
    v = AdvanceComposition(v, 2, 0, 0);
    assert(SkyColor(ComposeSky(v), 0, 0).r == 127);
    return 0;
}
