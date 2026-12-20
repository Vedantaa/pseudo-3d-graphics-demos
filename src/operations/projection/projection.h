#ifndef PROJECTION_H
#define PROJECTION_H

#include "raylib.h"

typedef struct
{
    Rectangle view;
    Vector2 origin;
    float angle;       // Radians
    float distance;    // Projection plane distance in pixels
    int stripWidth;
} Projection;

float ProjectionDistance(float viewWidth, float fovDegrees);
float RayAngle(Projection projection, int strip);
float PerpendicularDepth(float distance, float rayAngle, float viewAngle);
float ProjectHeight(float height, float distance, float depth);

#endif
