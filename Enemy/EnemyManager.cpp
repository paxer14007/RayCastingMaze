
#include "EnemyManager.h"

#include "../Settings/Settings.h"
#include "../Player/Player.h"
#include "../Maze/Maze.h"

#include <random>
#include <cmath>

#include "SDL_image.h"

static std::vector<Enemy> enemies;

bool initializeEnemies(
    SDL_Renderer* renderer,
    int count,
    const char* texturePath,
    float worldHeight
)
{
    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<int> position(
        1, MAZE_SIZE - 2
    );

    int spawned = 0;
    int attempts = 0;

    const int maxAttempts = count * 100;

    while (spawned < count && attempts < maxAttempts)
    {
        ++attempts;

        int x = position(rng);
        int y = position(rng);

        if (isWall(x, y))
            continue;

        float spawnX = x + 0.5f;
        float spawnY = y + 0.5f;

        float dx = spawnX - playerX;
        float dy = spawnY - playerY;

        if (dx * dx + dy * dy < 9.0f)
            continue;

        bool occupied = false;

        for (const Enemy& enemy : enemies)
        {
            float ex = spawnX - enemy.sprite.x;
            float ey = spawnY - enemy.sprite.y;

            if (ex * ex + ey * ey < 2.25f)
            {
                occupied = true;
                break;
            }
        }

        if (occupied)
            continue;

        Enemy enemy{};

        if (!loadSprite(
            renderer,
            enemy.sprite,
            texturePath,
            spawnX,
            spawnY,
            worldHeight
        ))
        {
            SDL_Log("Failed to load enemy: %s", IMG_GetError());
            return false;
        }

        enemies.push_back(enemy);
        ++spawned;
    }

    SDL_Log("Spawned %d enemies out of %d", spawned, count);

    return spawned == count;
}

void cleanupEnemies()
{
    for (Enemy& enemy : enemies)
        destroySprite(enemy.sprite);

    enemies.clear();
}

std::vector<Enemy>& getEnemies()
{
    return enemies;
}
