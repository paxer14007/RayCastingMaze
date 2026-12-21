
#pragma once

#include "Enemy.h"

#include <SDL.h>
#include <vector>

bool initializeEnemies(
    SDL_Renderer* renderer,
    int count,
    const char* texturePath,
    float worldHeight
);

void cleanupEnemies();

std::vector<Enemy>& getEnemies();

