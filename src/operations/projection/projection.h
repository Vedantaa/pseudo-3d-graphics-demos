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
    float elevation;   // Camera offset above the original floor, in world units
} Projection;

float EyeHeightTiles(void);
float ProjectionDistance(float viewWidth, float fovDegrees);
float RayAngle(Projection projection, int strip);
float PerpendicularDepth(float distance, float rayAngle, float viewAngle);
float ProjectHeight(float height, float distance, float depth);

Rectangle ProjectWall(Projection projection, int strip, int height, float depth, float clipBottom);
Rectangle GroundSource(Projection projection, int strip, Rectangle destination, float projectionScale);

Rectangle WallSource(Projection projection, Rectangle wall, float depth, float u, int width, int height);

#endif
