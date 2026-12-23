#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stdint.h>

// Signed directions range from -1 to 1. Button presses last one frame.
typedef struct
{
    float forward, strafe, turn;
    bool sprint, jump;
} PlayerInput;

typedef struct
{
    float fov;
    bool wider, narrower, toggleWall, toggleSky, switchPanel;
    // The two panels share six control pairs. Ground uses the first four.
    float scaleOrDrift, contrastOrBands, speedOrAmplitude, responseOrPhase;
    float pulseRate, pulseDepth;
} VisualInput;

typedef struct
{
    PlayerInput player;
    VisualInput visual;
    float rotationSpeed;
    bool reset;
    uint32_t resetSeed; // Used only on reset
} FrameInput;

uint32_t RandomSkySeed(void);
FrameInput ReadFrameInput(void);

#endif
