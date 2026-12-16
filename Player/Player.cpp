#include "Player.h"
#include "../Settings/Settings.h"
#include "../Maze/Maze.h"

#include <algorithm>
#include <cmath>

bool canMove(float x, float y)
{
    const float r = PLAYER_RADIUS;

    return
        !isWall(static_cast<int>(std::floor(x - r)), static_cast<int>(std::floor(y - r))) &&
        !isWall(static_cast<int>(std::floor(x + r)), static_cast<int>(std::floor(y - r))) &&
        !isWall(static_cast<int>(std::floor(x - r)), static_cast<int>(std::floor(y + r))) &&
        !isWall(static_cast<int>(std::floor(x + r)), static_cast<int>(std::floor(y + r)));
}

void movePlayer(float dx, float dy)
{
    // حرکت مستقل روی محور X
    if (canMove(playerX + dx, playerY))
        playerX += dx;

    // حرکت مستقل روی محور Y
    if (canMove(playerX, playerY + dy))
        playerY += dy;
}

void rotatePlayer(int mouseDeltaX)
{
    playerAngle += ROT_SPEED * mouseDeltaX;

    constexpr float TWO_PI = 2.0f * PI;
    playerAngle = std::fmod(playerAngle + TWO_PI, TWO_PI);
}

void updatePlayer(const Uint8* keys, float deltaTime)
{
    float moveX = 0.0f;
    float moveY = 0.0f;

    if (keys[SDL_SCANCODE_W])
    {
        moveX += std::cos(playerAngle);
        moveY += std::sin(playerAngle);
    }

    if (keys[SDL_SCANCODE_S])
    {
        moveX -= std::cos(playerAngle);
        moveY -= std::sin(playerAngle);
    }

    if (keys[SDL_SCANCODE_A])
    {
        moveX += std::cos(playerAngle - PI / 2.0f);
        moveY += std::sin(playerAngle - PI / 2.0f);
    }

    if (keys[SDL_SCANCODE_D])
    {
        moveX += std::cos(playerAngle + PI / 2.0f);
        moveY += std::sin(playerAngle + PI / 2.0f);
    }

    // جلوگیری از سریع‌تر شدن حرکت مورب
    const float length = std::sqrt(moveX * moveX + moveY * moveY);

    if (length > 0.0f)
    {
        moveX /= length;
        moveY /= length;
    }

    movePlayer(
        moveX * MOVE_SPEED * deltaTime,
        moveY * MOVE_SPEED * deltaTime
    );
}
