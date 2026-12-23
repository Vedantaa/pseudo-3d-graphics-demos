#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

// Signed directions range from -1 to 1. A jump press lasts one frame.
typedef struct
{
    float forward, strafe, turn;
    bool sprint, jump;
} PlayerInput;

PlayerInput ReadPlayerInput(void);

#endif
