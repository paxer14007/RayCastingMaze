#include "Maze.h"
#include "../Settings/Settings.h"

#include <algorithm>
#include <random>

void generateMaze(int x, int y)
{
    maze[x][y] = false;

    const int dx[4] = { 0, 0, 2, -2 };
    const int dy[4] = { 2, -2, 0, 0 };
    int directions[4] = { 0, 1, 2, 3 };

    static std::mt19937 rng(std::random_device{}());
    std::shuffle(std::begin(directions), std::end(directions), rng);

    for (int direction : directions)
    {
        const int nx = x + dx[direction];
        const int ny = y + dy[direction];

        if (nx > 0 && ny > 0 &&
            nx < MAZE_SIZE - 1 && ny < MAZE_SIZE - 1 &&
            maze[nx][ny])
        {
            maze[x + dx[direction] / 2][y + dy[direction] / 2] = false;
            generateMaze(nx, ny);
        }
    }
}

void initializeMaze()
{
    for (auto& row : maze)
        for (bool& cell : row)
            cell = true;

    generateMaze(1, 1);

    maze[1][1] = false;
    maze[MAZE_SIZE - 2][MAZE_SIZE - 2] = false;
}

bool isWall(int x, int y)
{
    if (x < 0 || y < 0 || x >= MAZE_SIZE || y >= MAZE_SIZE)
        return true;

    return maze[x][y];
}
