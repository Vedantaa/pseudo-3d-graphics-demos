#ifndef MOV_PARAMS_H
#define MOV_PARAMS_H

typedef struct
{
    float moveSpeed;
    float rotationSpeed;
} MovementParameters;

MovementParameters CreateMovementParameters(void);
MovementParameters UpdateMovementParameters(MovementParameters pars, float dt);

#endif
