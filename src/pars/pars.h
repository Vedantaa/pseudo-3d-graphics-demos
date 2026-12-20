#ifndef PARS_H
#define PARS_H

#include "../sky/sky.h"

typedef struct
{
    float fov;
    float rotationSpeed;
    int stripWidth;
    Sky sky;
} Parameters;

// Functions
Parameters CreateParameters(void);
Parameters UpdateParameters(Parameters pars, float dt);

#endif
