#ifndef FRAME_H
#define FRAME_H

#include "composition/composition.h"
#include "player/player.h"
#include "sources/input/input.h"

// Advance one frame without a window. Only the player and composition change.
void UpdateFrame(Player *player, Composition *composition, const Map *map,
                 PlayerInput input, float dt);

#endif
