#pragma once

#include <SDL.h>

bool initSDL(SDL_Window*& window, SDL_Renderer*& renderer);
bool processEvents();
void cleanupSDL(SDL_Window* window, SDL_Renderer* renderer);
