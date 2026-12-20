#pragma once

constexpr int MAZE_SIZE = 21;
constexpr float PI = 3.14159265f;
constexpr float FOV = 60.0f * PI / 180.0f;
constexpr float MOVE_SPEED = 3.0f;
constexpr float ROT_SPEED = 0.005f;
constexpr float PLAYER_RADIUS = 0.18f;
constexpr float WALL_HEIGHT = 0.85f;

extern bool maze[MAZE_SIZE][MAZE_SIZE];

extern float playerX;
extern float playerY;
extern float playerAngle;

extern int screenWidth;
extern int screenHeight;
