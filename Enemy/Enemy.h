
#pragma once

#include "../Sprite/Sprite.h"

#include <vector>
#include <utility>

enum class EnemyState
{
    Random,
    Chase,
    Attack,
    Dead
};

struct Enemy
{
    Sprite sprite;

    EnemyState state = EnemyState::Random;

    float speed = 1.0f;
    float health = 100.0f;

    // خانه مقصد
    int targetX = -1;
    int targetY = -1;

    // زمان انتخاب مقصد جدید
    float decisionTimer = 0.0f;

    // مسیر تعقیب بازیکن با A*
    std::vector<std::pair<int, int>> path;

    int pathIndex = 0;
};
