#include "frame.h"
#include <math.h>

void UpdateFrame(Player *player, Composition *composition, const Map *map,
                 PlayerInput input, float dt)
{
    Vector2 before = player->position;
    *player = UpdatePlayer(*player, input, map, dt);

    // Measure travel after collision and sliding.
    float distance = hypotf(player->position.x - before.x, player->position.y - before.y);
    *composition = AdvanceComposition(*composition, dt, distance, player->angle, player->elevation);
}
