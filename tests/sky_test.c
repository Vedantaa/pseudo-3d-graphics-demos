#include "../src/composition/composition.h"
#include "../src/operations/sky/sky.h"
#include <assert.h>
#include <math.h>

int main(void)
{
    Composition v = CreateComposition();
    v.params.sky = (SkyParameters){.colorHz = 0.25f, .amplitude = 1, .bands = 1};
    Sky sky = ComposeSky(v);
    Color top = SkyColor(sky, 0);
    assert(top.g > top.r && top.r > top.b && top.a == 255);
    assert(SkyColor(sky, 0.25f).r == 255);
    v = AdvanceComposition(v, 1);
    assert(SkyColor(ComposeSky(v), 0).r == 255);
    v.params.sky.colorHz = -0.25f;
    v = AdvanceComposition(v, 1);
    assert(fabsf(v.colorPhase) < 0.0001f);

    v.params.sky = (SkyParameters){.pulseHz = 0.25f, .pulseDepth = 0.5f};
    assert(SkyColor(ComposeSky(v), 0).r == 127);
    v = AdvanceComposition(v, 2);
    Color dim = SkyColor(ComposeSky(v), 1);
    assert(dim.r == 63 && dim.g == dim.r && dim.b == dim.r);
    v = AdvanceComposition(v, 2);
    assert(SkyColor(ComposeSky(v), 0).r == 127);
    return 0;
}
