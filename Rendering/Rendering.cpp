#include "Rendering.h"
#include "../Settings/Settings.h"
#include "../Maze/Maze.h"
#include "../Raycasting/Raycasting.h"
#include "../Sprite/Sprite.h"
#include "../Enemy/EnemyManager.h"

#include <algorithm>
#include <cmath>
#include <vector>

// فاصله دیوار از دوربین برای هر ستون صفحه
std::vector<float> zBuffer;

void drawBackground(SDL_Renderer* renderer)
{
    SDL_Rect ceiling = { 0, 0, screenWidth, screenHeight / 2 };
    SDL_SetRenderDrawColor(renderer, 35, 40, 55, 255);
    SDL_RenderFillRect(renderer, &ceiling);

    SDL_Rect floorRect = {
        0, screenHeight / 2, screenWidth, screenHeight / 2
    };
    SDL_SetRenderDrawColor(renderer, 65, 60, 50, 255);
    SDL_RenderFillRect(renderer, &floorRect);
}

void drawWalls(SDL_Renderer* renderer)
{
    const float projectionPlane =
        (screenWidth * 0.5f) / std::tan(FOV * 0.5f);

    zBuffer.resize(screenWidth);

    for (int x = 0; x < screenWidth; ++x)
    {
        const float cameraX = 2.0f * x / static_cast<float>(screenWidth) - 1.0f;
        const float rayAngle =
            playerAngle + std::atan(cameraX * std::tan(FOV * 0.5f));

        float distance = 0.0f;
        float wallPosition = 0.0f;
        int wallSide = 0;

        castRay(rayAngle, distance, wallSide, wallPosition);

        // اصلاح خطای Fish-eye
        float correctedDistance =
            distance * std::cos(rayAngle - playerAngle);

        correctedDistance = std::max(correctedDistance, 0.001f);

        zBuffer[x] = correctedDistance;

        const int lineHeight = static_cast<int>(
            projectionPlane * WALL_HEIGHT / correctedDistance
        );

        int drawStart = screenHeight / 2 - lineHeight / 2;
        int drawEnd = screenHeight / 2 + lineHeight / 2;

        drawStart = std::max(drawStart, 0);
        drawEnd = std::min(drawEnd, screenHeight - 1);

        float light = 255.0f / (1.0f + correctedDistance * 0.18f);

        if (wallSide == 1)
            light *= 0.70f;

        const Uint8 shade = static_cast<Uint8>(
            std::clamp(light, 25.0f, 255.0f)
        );

        SDL_SetRenderDrawColor(renderer, shade, shade, shade, 255);
        SDL_RenderDrawLine(renderer, x, drawStart, x, drawEnd);
    }
}



void drawMiniMap(SDL_Renderer* renderer)
{
    constexpr int cellSize = 10;
    constexpr int offsetX = 15;
    constexpr int offsetY = 15;

    for (int x = 0; x < MAZE_SIZE; ++x)
    {
        for (int y = 0; y < MAZE_SIZE; ++y)
        {
            SDL_Rect cell = {
                offsetX + x * cellSize,
                offsetY + y * cellSize,
                cellSize - 1,
                cellSize - 1
            };

            if (maze[x][y])
                SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
            else
                SDL_SetRenderDrawColor(renderer, 35, 35, 35, 255);

            SDL_RenderFillRect(renderer, &cell);
        }
    }

    const float px = offsetX + playerX * cellSize;
    const float py = offsetY + playerY * cellSize;

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    SDL_Rect player = {
        static_cast<int>(px) - 3,
        static_cast<int>(py) - 3,
        6, 6
    };
    SDL_RenderFillRect(renderer, &player);

    SDL_RenderDrawLine(
        renderer,
        static_cast<int>(px),
        static_cast<int>(py),
        static_cast<int>(px + std::cos(playerAngle) * 20),
        static_cast<int>(py + std::sin(playerAngle) * 20)
    );
}

void renderGame(SDL_Renderer* renderer)
{
    SDL_GetRendererOutputSize(renderer, &screenWidth, &screenHeight);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    drawBackground(renderer);
    drawWalls(renderer);
    drawSprites(renderer);
    drawMiniMap(renderer);


}


const std::vector<float>& getZBuffer()
{
    return zBuffer;
}