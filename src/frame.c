#include "frame.h"
#include <math.h>

void UpdateFrame(Player *player, Composition *composition, const Map *map,
                 FrameInput input, float dt)
{
    if (input.reset)
    {
        *composition = CreateComposition(input.resetSeed);
        player->movement = CreateMovementParameters();
    }
    else
    {
        composition->params = UpdateVisualParameters(composition->params, input.visual, dt);
        player->movement = UpdateMovementParameters(player->movement, input.rotationSpeed, dt);
    }

    Vector2 before = player->position;
    *player = UpdatePlayer(*player, input.player, map, dt);

    // Drive both surfaces with displacement after collision and sliding.
    float distance = hypotf(player->position.x - before.x, player->position.y - before.y);
    *composition = AdvanceComposition(*composition, dt, distance, player->angle);
}
