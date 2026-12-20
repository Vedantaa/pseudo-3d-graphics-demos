#include "../src/sky/sky.h"
#include <assert.h>
#include <math.h>

int main(void)
{
    Sky sky = {.colorHz = 0.25f, .amplitude = 1, .bands = 1};
    Color top = SkyColor(sky, 0);
    assert(top.g > top.r && top.r > top.b && top.a == 255);
    assert(SkyColor(sky, 0.25f).r == 255);
    sky = AdvanceSky(sky, 1);
    assert(SkyColor(sky, 0).r == 255);
    sky.colorHz = -0.25f;
    sky = AdvanceSky(sky, 1);
    assert(fabsf(sky.colorPhase) < 0.0001f);

    sky = (Sky){.pulseHz = 0.25f, .pulseDepth = 0.5f};
    assert(SkyColor(sky, 0).r == 127);
    sky = AdvanceSky(sky, 2);
    Color dim = SkyColor(sky, 1);
    assert(dim.r == 63 && dim.g == dim.r && dim.b == dim.r);
    assert(SkyColor(AdvanceSky(sky, 2), 0).r == 127);
    return 0;
}
