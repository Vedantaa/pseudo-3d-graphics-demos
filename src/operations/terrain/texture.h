#ifndef GROUND_TEXTURE_H
#define GROUND_TEXTURE_H

typedef struct
{
    float scale, contrast;
    float speed, response; // Drift per second and per tile traveled
} GroundParameters;

GroundParameters GroundDefaults(void);
GroundParameters AdjustGround(GroundParameters ground, float scale, float contrast,
                              float speed, float response, float dt);
float AdvanceGroundDrift(float drift, GroundParameters ground, float dt, float distance);

#endif
