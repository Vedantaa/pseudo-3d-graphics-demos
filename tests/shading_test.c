#include "../src/composition/composition.h"
#include <assert.h>

int main(void)
{
    assert(CreateComposition().params.posterise);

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
