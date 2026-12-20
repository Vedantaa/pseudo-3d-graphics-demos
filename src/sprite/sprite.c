#include "sprite.h"
#include <math.h>

typedef struct
{
    float depth;
    Rectangle bounds;
} ProjectedSprite;

Vector2 SpriteCenter(const Map *map, int index)
{
    return (Vector2){(map->sprites[index].x + 0.5f) * TILE_SIZE,
                     (map->sprites[index].y + 0.5f) * TILE_SIZE};
}

void DrawSprites(const Map *map, Player player, Texture2D texture, Rectangle view,
                 float projectionDistance, const float *wallDepth, int stripWidth)
{
    if (!texture.id) return;

    const float worldHeight = TILE_SIZE;
    const float forwardX = cosf(player.angle);
    const float forwardY = sinf(player.angle);
    ProjectedSprite visible[MAX_SPRITES];
    int count = 0;

    for (int i = 0; i < map->spriteCount; i++)
    {
        Vector2 center = SpriteCenter(map, i);
        float dx = center.x - player.position.x;
        float dy = center.y - player.position.y;
        float depth = dx * forwardX + dy * forwardY;
        if (depth < 1.0f) continue;

        float lateral = dy * forwardX - dx * forwardY;
        float pixelsPerUnit = projectionDistance / depth;
        float x = view.x + view.width / 2 + lateral * pixelsPerUnit;
        float height = worldHeight * pixelsPerUnit;
        float width = height * texture.width / texture.height;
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

    for (int i = 0; i < count; i++)
    {
        Rectangle bounds = visible[i].bounds;
        for (int ray = 0; ray < (int)view.width / stripWidth; ray++)
        {
            float x = view.x + ray * stripWidth;
            if (x >= bounds.x + bounds.width) break;
            if (x + stripWidth <= bounds.x || visible[i].depth >= wallDepth[ray]) continue;

            // Sample only the part of the PNG inside this wall strip.
            float left = fmaxf(x, bounds.x);
            float right = fminf(x + stripWidth, bounds.x + bounds.width);
            float ratio = texture.width / bounds.width;
            Rectangle src = {(left - bounds.x) * ratio, 0, (right - left) * ratio, texture.height};
            Rectangle dst = {left, bounds.y, right - left, bounds.height};
            DrawTexturePro(texture, src, dst, (Vector2){0}, 0, WHITE);
        }
    }
}
