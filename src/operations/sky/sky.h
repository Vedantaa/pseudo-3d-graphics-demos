#ifndef SKY_H
#define SKY_H

#include "raylib.h"
#include <stdint.h>
#include "../projection/projection.h"
#include "../signals/signals.h"
// Normalized coordinates across the upper half of the view. v = 1 is the horizon.
Color SkyColor(Signals signals, Projection view, float u, float v);
// Writes width * height RGBA pixels into the caller's buffer.
void PaintSky(Signals signals, Projection view, Color *pixels, int width, int height);

#endif
