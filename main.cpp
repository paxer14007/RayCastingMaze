#define SDL_MAIN_HANDLED

#include <SDL.h>
#include <algorithm>

#include "Game/Game.h"
#include "Maze/Maze.h"
#include "Player/Player.h"
#include "Rendering/Rendering.h"
#include "Menu/Menu.h"
#include "Sprite/Sprite.h"
#include "Enemy/EnemyAI.h"
#include "Enemy/EnemyManager.h"

int main()
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!initSDL(window, renderer))
        return 1;

    initializeMaze();

    if (!initializeSprites(renderer))
    {
        cleanupSDL(window, renderer);
        return 1;
    }
    initializeEnemies(
    renderer,
    5,
    "assets/Textures/Enemies/skeleton.png",
    0.8f
);


   



    bool running = true;
    bool menuOpen = false;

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


        processEvents(menuOpen, running);

        SDL_PumpEvents();


        if (!menuOpen)
            updatePlayer(keys, deltaTime);
            updateEnemies(deltaTime);

        renderGame(renderer);

        if (menuOpen)
            drawMenu(renderer);

        SDL_RenderPresent(renderer);
    }

    cleanupSprites();
    cleanupSDL(window, renderer);
    return 0;
}
