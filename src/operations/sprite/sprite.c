#include "sprite.h"
#include <math.h>

Vector2 SpriteCenter(const Map *map, int index)
{
    return (Vector2){(map->sprites[index].x + 0.5f) * TILE_SIZE,
                     (map->sprites[index].y + 0.5f) * TILE_SIZE};
}

int ProjectSprites(const Map *map, Projection projection, Vector2 imageSize,
                   ProjectedSprite visible[MAX_SPRITES])
{
    const Rectangle view = projection.view;
    const float forwardX = cosf(projection.angle);
    const float forwardY = sinf(projection.angle);
    int count = 0;

    for (int i = 0; i < map->spriteCount; i++)
    {
        Vector2 center = SpriteCenter(map, i);
        float dx = center.x - projection.origin.x;
        float dy = center.y - projection.origin.y;
        float depth = dx * forwardX + dy * forwardY;
        if (depth < 1.0f) continue;

        float lateral = dy * forwardX - dx * forwardY;
        float pixelsPerUnit = projection.distance / depth;
        float x = view.x + view.width / 2 + lateral * pixelsPerUnit;
        float height = TILE_SIZE * pixelsPerUnit;
        float width = height * imageSize.x / imageSize.y;
        Rectangle bounds = {x - width / 2, view.y + (view.height - height) / 2,
                            width, height};
        if (bounds.x + width <= view.x || bounds.x >= view.x + view.width) continue;

        // Draw transparent images back to front.
        int j = count++;
        while (j > 0 && visible[j - 1].depth < depth)
        {
            visible[j] = visible[j - 1];
            j--;
        }
        visible[j] = (ProjectedSprite){depth, bounds};
    }

    return count;
}

// An empty strip is outside the sprite or hidden behind the wall.
SpriteStrip ClipSprite(ProjectedSprite sprite, Vector2 imageSize,
                       float x, int stripWidth, float wallDepth)
{
    Rectangle bounds = sprite.bounds;
    float left = fmaxf(x, bounds.x);
    float right = fminf(x + stripWidth, bounds.x + bounds.width);
    if (left >= right || sprite.depth >= wallDepth)
        return (SpriteStrip){0};

    float ratio = imageSize.x / bounds.width;
    return (SpriteStrip){
        .src = {(left - bounds.x) * ratio, 0, (right - left) * ratio, imageSize.y},
        .dst = {left, bounds.y, right - left, bounds.height}
    };
}
