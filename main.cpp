#define SDL_MAIN_HANDLED

#include <SDL.h>
#include <algorithm>

#include "Game/Game.h"
#include "Maze/Maze.h"
#include "Player/Player.h"
#include "Rendering/Rendering.h"

int main()
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!initSDL(window, renderer))
        return 1;

    initializeMaze();

    bool running = true;
    Uint64 previousTime = SDL_GetPerformanceCounter();

    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    while (running)
    {
        const Uint64 currentTime = SDL_GetPerformanceCounter();

        float deltaTime = static_cast<float>(
            currentTime - previousTime
        ) / SDL_GetPerformanceFrequency();

        previousTime = currentTime;
        deltaTime = std::min(deltaTime, 0.05f);

        running = processEvents();

        SDL_PumpEvents();
        updatePlayer(keys, deltaTime);
        renderGame(renderer);
    }

    cleanupSDL(window, renderer);
    return 0;
}
