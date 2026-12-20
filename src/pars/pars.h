#ifndef PARS_H
#define PARS_H

typedef struct
{
    float fov;
    float rotationSpeed;
    int stripWidth;
} Parameters;

// Functions
Parameters CreateParameters(void);
Parameters UpdateParameters(Parameters pars, float dt);
void DrawParameters(Parameters pars);

#endif
