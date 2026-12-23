#ifndef SIGNALS_H
#define SIGNALS_H

#include <stdint.h>

// Mirrors the Rust Signals layout. Positions and speeds use world units.
typedef struct
{
    double time;          // Elapsed seconds
    double distance;      // Total horizontal travel after collision
    float speed;          // Horizontal world units per second
    float heading;        // Radians
    float height;         // Camera offset from its resting height
    float verticalSpeed;  // Rate of change of camera height
    float pulse;          // Oscillator in [0, 1]
    uint32_t seed;
} Signals;

float AdvancePhase(float phase, float hz, float dt);
float Pulse(float phase, float depth);

#endif
