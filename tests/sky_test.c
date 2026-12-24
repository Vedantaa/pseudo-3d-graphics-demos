#include "../src/composition/composition.h"
#include "../src/operations/sky/sky.h"
#include "../src/sources/map/map.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>

static int DifferenceAt(Signals a, Projection viewA, Signals b, Projection viewB)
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
            sum += abs(first.g - second.g);
        }
    }
    return sum;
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
    Signals oil = initial.signals;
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
    Signals later = AdvanceComposition(initial, 0.5f, 0.0f, 0.0f, 0).signals;
    assert(DifferenceAt(oil, view, later, view) > 128);
    Projection moved = view;
    moved.origin.y += TILE_SIZE;
    assert(DifferenceAt(oil, view, oil, moved) > 128);
    Projection turned = view;
    turned.angle = 2 * PI;
    assert(DifferenceAt(oil, view, oil, turned) == 0);
}

int main(void)
{
    CheckOil();
    return 0;
}
