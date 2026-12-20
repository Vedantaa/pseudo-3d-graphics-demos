#include "projection.h"
#include <math.h>

float ProjectionDistance(float viewWidth, float fovDegrees)
{
    return (viewWidth / 2.0f) / tanf(fovDegrees * DEG2RAD / 2.0f);
}

float RayAngle(Projection projection, int strip)
{
    float offset = (strip + 0.5f) * projection.stripWidth - projection.view.width / 2.0f;
    return projection.angle + atanf(offset / projection.distance);
}

// Measure along the camera axis to avoid fisheye distortion.
float PerpendicularDepth(float distance, float rayAngle, float viewAngle)
{
    return distance * cosf(rayAngle - viewAngle);
}

float ProjectHeight(float height, float distance, float depth)
{
    return height * distance / fmaxf(depth, 0.01f);
}
