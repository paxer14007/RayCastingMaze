
#include "EnemyAI.h"

#include "EnemyManager.h"

#include "../Maze/Maze.h"

#include <random>
#include <cmath>
#include <vector>
#include <algorithm>

static std::mt19937 rng(std::random_device{}());

// انتخاب مقصد تصادفی
static void chooseRandomTarget(Enemy& enemy)
{
    const int currentX = static_cast<int>(enemy.sprite.x);
    const int currentY = static_cast<int>(enemy.sprite.y);

    // چهار جهت حرکت
    const int directions[4][2] =
    {
        { 0, -1 }, // بالا
        { 0,  1 }, // پایین
        {-1,  0 }, // چپ
        { 1,  0 }  // راست
    };

    std::vector<std::pair<int, int>> validCells;

    for (const auto& direction : directions)
    {
        const int x = currentX + direction[0];
        const int y = currentY + direction[1];

        if (!isWall(x, y))
            validCells.push_back({ x, y });
    }

    if (validCells.empty())
        return;

    std::uniform_int_distribution<int> distribution(
        0,
        static_cast<int>(validCells.size()) - 1
    );

    const auto target = validCells[distribution(rng)];

    enemy.targetX = target.first;
    enemy.targetY = target.second;
}

// حرکت دشمن به سمت مقصد
static void moveEnemy(Enemy& enemy, float deltaTime)
{
    if (enemy.targetX < 0 || enemy.targetY < 0)
        return;

    const float targetX = enemy.targetX + 0.5f;
    const float targetY = enemy.targetY + 0.5f;

    const float dx = targetX - enemy.sprite.x;
    const float dy = targetY - enemy.sprite.y;

    const float distance = std::sqrt(dx * dx + dy * dy);

    const float step = enemy.speed * deltaTime;

    // رسیدن به مقصد
    if (distance <= step || distance < 0.001f)
    {
        enemy.sprite.x = targetX;
        enemy.sprite.y = targetY;

        enemy.targetX = -1;
        enemy.targetY = -1;

        return;
    }

    // حرکت در راستای مقصد
    const float moveX = (dx / distance) * step;
    const float moveY = (dy / distance) * step;

    const float nextX = enemy.sprite.x + moveX;
    const float nextY = enemy.sprite.y + moveY;

    if (!isWall(
        static_cast<int>(nextX),
        static_cast<int>(nextY)
    ))
    {
        enemy.sprite.x = nextX;
        enemy.sprite.y = nextY;
    }
    else
    {
        enemy.targetX = -1;
        enemy.targetY = -1;
    }
}

// به‌روزرسانی تمام دشمن‌ها
void updateEnemies(float deltaTime)
{
    for (Enemy& enemy : getEnemies())
    {
        if (enemy.state == EnemyState::Dead)
            continue;

        if (enemy.state != EnemyState::Random)
            continue;

        // اگر مقصد نداریم، مقصد جدید انتخاب کن
        if (enemy.targetX == -1)
        {
            chooseRandomTarget(enemy);
        }

        // حرکت به سمت مقصد
        moveEnemy(enemy, deltaTime);

        SDL_Log("Updating enemies: %d",
    static_cast<int>(getEnemies().size()));

        SDL_Log(
    "Enemy position: X=%.2f Y=%.2f",
    enemy.sprite.x,
    enemy.sprite.y
);
    }
}
