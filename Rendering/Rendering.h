#pragma once

#include <SDL.h>
#include <vector>

void drawBackground(SDL_Renderer* renderer);
void drawWalls(SDL_Renderer* renderer);
void drawMiniMap(SDL_Renderer* renderer);
void renderGame(SDL_Renderer* renderer);

const std::vector<float>& getZBuffer();
