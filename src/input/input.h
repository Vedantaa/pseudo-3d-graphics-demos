#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

typedef struct
{
    float forward;
    float strafe;
    float turn;
    bool sprint;
} PlayerInput;

PlayerInput ReadPlayerInput(void);

#endif
