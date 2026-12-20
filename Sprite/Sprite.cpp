
#include "Sprite.h"

#include "../Settings/Settings.h"
#include "../Player/Player.h"
#include "../Rendering/Rendering.h"

#include <SDL_image.h>

#include <algorithm>
#include <cmath>
#include <vector>


static std::vector<Sprite> sprites;

bool loadSprite(
    SDL_Renderer* renderer,
    Sprite& sprite,
    const char* path,
    float x,
    float y,
    float worldHeight
)
{
    SDL_Surface* surface = IMG_Load(path);

    if (!surface)
        return false;

    sprite.texture = SDL_CreateTextureFromSurface(
        renderer,
        surface
    );

    sprite.width = surface->w;
    sprite.height = surface->h;

    SDL_FreeSurface(surface);

    if (!sprite.texture)
        return false;

    SDL_SetTextureBlendMode(
        sprite.texture,
        SDL_BLENDMODE_BLEND
    );

    sprite.x = x;
    sprite.y = y;
    sprite.worldHeight = worldHeight;
    sprite.visible = true;

    return true;
}
bool initializeSprites(SDL_Renderer* renderer)
{
    Sprite chest{};

    if (!loadSprite(
        renderer,
        chest,
        "assets/Textures/Items/chest.png",
        3.5f,
        1.5f,
        0.35f
    ))
    {
        SDL_Log("Failed to load chest: %s", IMG_GetError());
        return false;
    }

    sprites.push_back(chest);

    return true;
}



void destroySprite(Sprite& sprite)
{
    if (sprite.texture)
    {
        SDL_DestroyTexture(sprite.texture);
        sprite.texture = nullptr;
    }
}


void cleanupSprites()
{
    for (Sprite& sprite : sprites)
        destroySprite(sprite);

    sprites.clear();
}

void drawSprites(SDL_Renderer* renderer)
{

    const float dirX = std::cos(playerAngle);
    const float dirY = std::sin(playerAngle);

    const float planeX = -dirY * std::tan(FOV * 0.5f);
    const float planeY =  dirX * std::tan(FOV * 0.5f);

    const float projectionPlane =
        (screenWidth * 0.5f) / std::tan(FOV * 0.5f);

    const float determinant =
        planeX * dirY - dirX * planeY;

    if (std::fabs(determinant) < 0.0001f)
        return;

    const float invDet = 1.0f / determinant;

    const std::vector<float>& zBuffer = getZBuffer();
    if (zBuffer.size() != static_cast<size_t>(screenWidth))
        return;

    // مرتب‌سازی Spriteها از دورترین به نزدیک‌ترین
    std::vector<const Sprite*> sortedSprites;

    for (const Sprite& sprite : sprites)
    {
        if (sprite.visible && sprite.texture)
            sortedSprites.push_back(&sprite);
    }

    std::sort(
        sortedSprites.begin(),
        sortedSprites.end(),
        [](const Sprite* a, const Sprite* b)
        {
            const float dxA = a->x - playerX;
            const float dyA = a->y - playerY;

            const float dxB = b->x - playerX;
            const float dyB = b->y - playerY;

            return dxA * dxA + dyA * dyA >
                   dxB * dxB + dyB * dyB;
        }
    );

    for (const Sprite* sprite : sortedSprites)
    {
        const float relativeX = sprite->x - playerX;
        const float relativeY = sprite->y - playerY;

        // تبدیل مختصات جهان به مختصات دوربین
        const float transformX = invDet *
            (dirY * relativeX - dirX * relativeY);

        const float transformY = invDet *
            (-planeY * relativeX + planeX * relativeY);

        SDL_Log(
    "Sprite: transformX=%.2f | transformY=%.2f",
    transformX,
    transformY
);

        // Sprite پشت دوربین است
        if (transformY <= 0.01f)
            continue;

        // محاسبه موقعیت افقی روی صفحه
        const int screenX = static_cast<int>(
            screenWidth * 0.5f *
            (1.0f + transformX / transformY)
        );

        const int centerStripe = std::clamp(
    screenX, 0, screenWidth - 1
);

        SDL_Log(
            "Sprite depth: %.2f | Wall depth: %.2f | Screen X: %d",
            transformY,
            zBuffer[centerStripe],
            screenX
        );

        // محاسبه اندازه Sprite
        const int spriteHeight = static_cast<int>(
            projectionPlane * sprite->worldHeight / transformY
        );

        const float worldWidth =
            sprite->worldHeight *
            sprite->width / static_cast<float>(sprite->height);

        const int spriteWidth = static_cast<int>(
            projectionPlane * worldWidth / transformY
        );

        if (spriteHeight <= 0 || spriteWidth <= 0)
            continue;

        const int drawStartY =
    screenHeight / 2 +
    static_cast<int>(
        projectionPlane * (WALL_HEIGHT * 0.5f) / transformY
    ) - spriteHeight;
        const int drawStartX =
            screenX - spriteWidth / 2;

        const int drawEndX =
            drawStartX + spriteWidth;

        // رسم ستون به ستون برای بررسی Z-Buffer
        for (int stripe = std::max(drawStartX, 0);
             stripe < std::min(drawEndX, screenWidth);
             ++stripe)
        {
            if (transformY >= zBuffer[stripe])
               continue;

            const int textureX = std::clamp(
                (stripe - drawStartX) * sprite->width / spriteWidth,
                0,
                sprite->width - 1
            );

            SDL_Rect source = {
                textureX,
                0,
                1,
                sprite->height
            };

            SDL_Rect destination = {
                stripe,
                drawStartY,
                1,
                spriteHeight
            };

            SDL_RenderCopy(
                renderer,
                sprite->texture,
                &source,
                &destination
            );
        }
    }
}