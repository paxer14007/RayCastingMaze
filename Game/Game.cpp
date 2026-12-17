#include "Game.h"
#include "../Settings/Settings.h"
#include "../Player/Player.h"
#include "../Menu/Menu.h"

bool initSDL(SDL_Window*& window, SDL_Renderer*& renderer)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("SDL Init Error: %s", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow(
        "3D Maze - Raycasting",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screenWidth,
        screenHeight,
        SDL_WINDOW_RESIZABLE
    );

    if (!window)
    {
        SDL_Log("Window Error: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer)
    {
        SDL_Log("Renderer Error: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }
    if (!initMenu())
    {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        renderer = nullptr;
        window = nullptr;
        SDL_Quit();
        return false;
    }

    SDL_SetRelativeMouseMode(SDL_TRUE);
    return true;
}
void processEvents(bool& menuOpen, bool& running)
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            running = false;
            continue;
        }

        if (menuOpen)
        {
            handleMenuEvent(event, menuOpen, running);
            continue;
        }

        if (event.type == SDL_KEYDOWN &&
            event.key.keysym.sym == SDLK_ESCAPE &&
            !event.key.repeat)
        {
            menuOpen = true;
            resetMenu();
            SDL_SetRelativeMouseMode(SDL_FALSE);
            continue;
        }

        if (event.type == SDL_MOUSEMOTION)
            rotatePlayer(event.motion.xrel);
    }
}

void cleanupSDL(SDL_Window* window, SDL_Renderer* renderer)
{
    if (renderer)
        SDL_DestroyRenderer(renderer);

    if (window)
        SDL_DestroyWindow(window);

    SDL_Quit();
}
