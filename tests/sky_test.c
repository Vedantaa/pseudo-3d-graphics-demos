#include "../src/composition/composition.h"
#include "../src/operations/sky/sky.h"
#include "../src/sources/map/map.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>

static int DifferenceAt(Sky a, Projection viewA, Sky b, Projection viewB)
{
    int sum = 0;
    for (int y = 0; y < 8; y++)
    {
        for (int x = 0; x < 16; x++)
        {
            float u = (x + 0.5f) / 16;
            float v = (y + 0.5f) / 8;
            Color first = SkyColor(a, viewA, u, v);
            Color second = SkyColor(b, viewB, u, v);
            assert(first.a == 255);
            if (a.mode == SKY_CLOUDS) assert(abs(first.r - first.b) <= 12);
            sum += abs(first.g - second.g);
        }
    }
    return sum;
}

static int Difference(Sky a, Sky b)
{
    // Clouds and Julia sample their own panoramas.
    return DifferenceAt(a, (Projection){0}, b, (Projection){0});
}

static void CheckClouds(void)
{
    Composition initial = CreateComposition(12345);
    initial.params.skyMode = SKY_CLOUDS;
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
    initial.params.skyMode = SKY_JULIA;
    Sky start = ComposeSky(initial);
    assert(start.mode == SKY_JULIA);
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
    assert(ComposeSky(initial).mode == SKY_CLOUDS);
    initial.params = UpdateVisualParameters(initial.params, toggle, 0);
    assert(ComposeSky(initial).mode == SKY_RIPPLES);
    initial.params = UpdateVisualParameters(initial.params, toggle, 0);
    assert(ComposeSky(initial).mode == SKY_OIL);
    initial.params = UpdateVisualParameters(initial.params, toggle, 0);
    assert(Difference(start, ComposeSky(initial)) == 0);
}

static void CheckRipples(void)
{
    enum { WIDTH = 160, HEIGHT = 75, COUNT = WIDTH * HEIGHT };
    Color first[COUNT], later[COUNT], turned[COUNT];
    Composition initial = CreateComposition(7);
    initial.params.skyMode = SKY_RIPPLES;
    Projection view = {
        .view = {512, 0, 768, 720},
        .origin = {96, 480},
        .distance = ProjectionDistance(768, 155)
    };
    const Sky start = ComposeSky(initial);
    const Sky animated = ComposeSky(AdvanceComposition(initial, 0.5f, 0, 0));
    Projection turnedView = view;
    turnedView.angle = 2 * PI;
    PaintSky(start, view, first, WIDTH, HEIGHT);
    PaintSky(animated, view, later, WIDTH, HEIGHT);
    PaintSky(animated, turnedView, turned, WIDTH, HEIGHT);

    int black = 0, white = 0, changed = 0;
    for (int i = 0; i < COUNT; i++)
    {
        Color pixel = later[i];
        assert(pixel.r == pixel.g && pixel.g == pixel.b && pixel.a == 255);
        assert(pixel.r == turned[i].r && pixel.g == turned[i].g &&
               pixel.b == turned[i].b && pixel.a == turned[i].a);
        black += pixel.r == 0;
        white += pixel.r == 255;
        changed += first[i].r != pixel.r;
    }
    assert(black > COUNT / 2 && white > 0 && changed > 0);
    Projection moved = view;
    moved.origin.y += TILE_SIZE;
    assert(DifferenceAt(animated, view, animated, moved) > 128);
    Projection raised = view;
    raised.elevation += 36.0f;
    assert(DifferenceAt(animated, view, animated, raised) > 128);
    turnedView.angle = PI / 2;
    assert(DifferenceAt(animated, view, animated, turnedView) > 128);
    assert(SkyColor(animated, view, 0.5f, 1.0f).r == 0);
    raised.elevation = 100 * TILE_SIZE;
    assert(SkyColor(animated, raised, 0.5f, 0.3f).r == 0);

}

static void CheckOil(void)
{
    enum { WIDTH = 160, HEIGHT = 75 };
    Color pixels[WIDTH * HEIGHT];
    Projection view = {
        .view = {512, 0, 768, 720},
        .origin = {96, 480},
        .distance = ProjectionDistance(768, 155)
    };
    Composition initial = CreateComposition(7);
    initial.params.skyMode = SKY_OIL;
    Sky oil = ComposeSky(initial);
    PaintSky(oil, view, pixels, WIDTH, HEIGHT);
    int colour = 0, black = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        Color pixel = pixels[i];
        assert(pixel.a == 255);
        colour += pixel.r != pixel.g || pixel.g != pixel.b;
        black += pixel.r == 0 && pixel.g == 0 && pixel.b == 0;
    }
    assert(colour > WIDTH && black > WIDTH);
    Color horizon = SkyColor(oil, view, 0.5f, 1.0f);
    assert(horizon.r == 0 && horizon.g == 0 && horizon.b == 0);
    Sky later = ComposeSky(AdvanceComposition(initial, 0.5f, 0.0f, 0.0f));
    assert(DifferenceAt(oil, view, later, view) > 128);
    Projection moved = view;
    moved.origin.y += TILE_SIZE;
    assert(DifferenceAt(oil, view, oil, moved) > 128);
    Projection turned = view;
    turned.angle = 2 * PI;
    assert(DifferenceAt(oil, view, oil, turned) == 0);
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
    CheckRipples();
    CheckOil();
    Composition v = CreateComposition(0);
    v.params.skyMode = SKY_CLOUDS;
    v.params.sky = (SkyParameters){.colorHz = 0.25f, .amplitude = 1, .bands = 1};
    v = AdvanceComposition(v, 1, 0, 0);
    v.params.sky.colorHz = -0.25f;
    v = AdvanceComposition(v, 1, 0, 0);
    assert(fabsf(v.colorPhase) < 0.0001f);
    assert(fabsf(ComposeSky(v).drift) < 0.0001f);

    v.params.sky = (SkyParameters){.pulseHz = 0.25f, .pulseDepth = 0.5f};
    assert(SkyColor(ComposeSky(v), (Projection){0}, 0, 0).r == 127);
    v = AdvanceComposition(v, 2, 0, 0);
    Color dim = SkyColor(ComposeSky(v), (Projection){0}, 0, 1);
    assert(dim.r == 63 && dim.g == dim.r && dim.b == dim.r);
    v = AdvanceComposition(v, 2, 0, 0);
    assert(SkyColor(ComposeSky(v), (Projection){0}, 0, 0).r == 127);
    return 0;
}
