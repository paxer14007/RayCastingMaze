#pragma once

#include <SDL.h>

bool initSDL(SDL_Window*& window, SDL_Renderer*& renderer);
void processEvents(bool& menuOpen, bool& running);
void cleanupSDL(SDL_Window* window, SDL_Renderer* renderer);
