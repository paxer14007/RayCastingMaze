#include "Raycasting.h"
#include "../Settings/Settings.h"
#include "../Maze/Maze.h"

#include <algorithm>
#include <cmath>

void castRay(
    float rayAngle,
    float& wallDistance,
    int& wallSide,
    float& wallPosition)
{
    const float rayDirX = std::cos(rayAngle);
    const float rayDirY = std::sin(rayAngle);

    int mapX = static_cast<int>(std::floor(playerX));
    int mapY = static_cast<int>(std::floor(playerY));

    const float deltaDistX = (rayDirX == 0.0f)
        ? 1e30f : std::fabs(1.0f / rayDirX);

    const float deltaDistY = (rayDirY == 0.0f)
        ? 1e30f : std::fabs(1.0f / rayDirY);

    float sideDistX;
    float sideDistY;
    int stepX;
    int stepY;

    if (rayDirX < 0.0f)
    {
        stepX = -1;
        sideDistX = (playerX - mapX) * deltaDistX;
    }
    else
    {
        stepX = 1;
        sideDistX = (mapX + 1.0f - playerX) * deltaDistX;
    }

    if (rayDirY < 0.0f)
    {
        stepY = -1;
        sideDistY = (playerY - mapY) * deltaDistY;
    }
    else
    {
        stepY = 1;
        sideDistY = (mapY + 1.0f - playerY) * deltaDistY;
    }

    bool hit = false;

    // الگوریتم DDA: حرکت خانه‌به‌خانه در مسیر پرتو
    while (!hit)
    {
        if (sideDistX < sideDistY)
        {
            sideDistX += deltaDistX;
            mapX += stepX;
            wallSide = 0;
        }
        else
        {
            sideDistY += deltaDistY;
            mapY += stepY;
            wallSide = 1;
        }

        if (isWall(mapX, mapY))
            hit = true;
    }

    wallDistance = (wallSide == 0)
        ? sideDistX - deltaDistX
        : sideDistY - deltaDistY;

    wallDistance = std::max(wallDistance, 0.001f);

    if (wallSide == 0)
        wallPosition = playerY + wallDistance * rayDirY;
    else
        wallPosition = playerX + wallDistance * rayDirX;

    wallPosition -= std::floor(wallPosition);
}
