
#pragma once

#include <SDL.h>
#include <vector>

struct Sprite
{
    float x;
    float y;

    float worldHeight;

    SDL_Texture* texture;

    int width;
    int height;

    bool visible;
};


bool spawnEnemies(
    SDL_Renderer* renderer,
    int count,
    const char* texturePath,
    float worldHeight
);


bool loadSprite(
    SDL_Renderer* renderer,
    Sprite& sprite,
    const char* path,
    float x,
    float y,
    float worldHeight
);

void destroySprite(Sprite& sprite);


bool initializeSprites(SDL_Renderer* renderer);
void cleanupSprites();
void drawSprites(SDL_Renderer* renderer);

const std::vector<Sprite>& getStaticSprites();