
#define SDL_MAIN_HANDLED

#include <SDL.h>

#include <iostream>
#include <cmath>
#include <algorithm>
#include <random>
#include <cstdint>

using namespace std;

// ==================== SETTINGS ====================

const int MAZE_SIZE = 21;

const float FOV = 60.0f * 3.14159265f / 180.0f;

const float MOVE_SPEED = 3.0f;
const float ROT_SPEED = 0.005f;

const float PLAYER_RADIUS = 0.18f;

const float WALL_HEIGHT = 0.85f;

const int FPS = 60;

// ==================== GLOBAL VARIABLES ====================

bool maze[MAZE_SIZE][MAZE_SIZE];

float playerX = 1.5f;
float playerY = 1.5f;

float playerAngle = 0.0f;
float moveAngle =playerAngle;


int screenWidth = 800;
int screenHeight = 600;

// ==================== SDL INITIALIZATION ====================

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
        return false;
    }

    return true;
}

// ==================== MAZE GENERATION ====================

void generateMaze(int x, int y)
{
    maze[x][y] = false;

    int dx[4] = { 0, 0, 2, -2 };
    int dy[4] = { 2, -2, 0, 0 };

    int directions[4] = { 0, 1, 2, 3 };

    static mt19937 rng(random_device{}());

    shuffle(
        begin(directions),
        end(directions),
        rng
    );

    for (int i : directions)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (
            nx > 0 &&
            ny > 0 &&
            nx < MAZE_SIZE - 1 &&
            ny < MAZE_SIZE - 1 &&
            maze[nx][ny]
        )
        {
            maze[x + dx[i] / 2][y + dy[i] / 2] = false;

            generateMaze(nx, ny);
        }
    }
}

// ==================== COLLISION ====================

bool isWall(int x, int y)
{
    if (
        x < 0 ||
        y < 0 ||
        x >= MAZE_SIZE ||
        y >= MAZE_SIZE
    )
        return true;

    return maze[x][y];
}

bool canMove(float x, float y)
{
    float r = PLAYER_RADIUS;

    return
        !isWall((int)floor(x - r), (int)floor(y - r)) &&
        !isWall((int)floor(x + r), (int)floor(y - r)) &&
        !isWall((int)floor(x - r), (int)floor(y + r)) &&
        !isWall((int)floor(x + r), (int)floor(y + r));
}

void movePlayer(float dx, float dy)
{
    // حرکت مستقل در محور X
    if (canMove(playerX + dx, playerY))
    {
        playerX += dx;
    }

    // حرکت مستقل در محور Y
    if (canMove(playerX, playerY + dy))
    {
        playerY += dy;
    }
}

// ==================== RAYCASTING ====================

void castRay(
    float rayAngle,
    float& wallDistance,
    int& wallSide,
    float& wallPosition
)
{
    float rayDirX = cosf(rayAngle);
    float rayDirY = sinf(rayAngle);

    int mapX = (int)floor(playerX);
    int mapY = (int)floor(playerY);

    float deltaDistX =
        (rayDirX == 0.0f)
        ? 1e30f
        : fabsf(1.0f / rayDirX);

    float deltaDistY =
        (rayDirY == 0.0f)
        ? 1e30f
        : fabsf(1.0f / rayDirY);

    float sideDistX;
    float sideDistY;

    int stepX;
    int stepY;

    if (rayDirX < 0)
    {
        stepX = -1;
        sideDistX = (playerX - mapX) * deltaDistX;
    }
    else
    {
        stepX = 1;
        sideDistX = (mapX + 1.0f - playerX) * deltaDistX;
    }

    if (rayDirY < 0)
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

    // DDA Algorithm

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
        {
            hit = true;
        }
    }

    // فاصله روی مسیر پرتو

    if (wallSide == 0)
    {
        wallDistance = sideDistX - deltaDistX;
    }
    else
    {
        wallDistance = sideDistY - deltaDistY;
    }

    wallDistance = max(wallDistance, 0.001f);

    // محاسبه محل برخورد روی دیوار

    if (wallSide == 0)
    {
        wallPosition = playerY + wallDistance * rayDirY;
    }
    else
    {
        wallPosition = playerX + wallDistance * rayDirX;
    }

    wallPosition -= floor(wallPosition);
}

// ==================== WALL RENDERING ====================

void drawWalls(SDL_Renderer* renderer)
{
    const float projectionPlane =
        (screenWidth * 0.5f) / tanf(FOV * 0.5f);

    for (int x = 0; x < screenWidth; ++x)
    {
        float cameraX =
            2.0f * x / (float)screenWidth - 1.0f;

        float rayAngle =
            playerAngle +
            atanf(cameraX * tanf(FOV * 0.5f));

        float distance;
        float wallPosition;
        int wallSide;

        castRay(
            rayAngle,
            distance,
            wallSide,
            wallPosition
        );

        // Fish-eye correction

        float correctedDistance =
            distance * cosf(rayAngle - playerAngle);

        correctedDistance =
            max(correctedDistance, 0.001f);

        // Perspective projection

        int lineHeight = (int)(
            projectionPlane *
            WALL_HEIGHT /
            correctedDistance
        );

        int drawStart =
            screenHeight / 2 - lineHeight / 2;

        int drawEnd =
            screenHeight / 2 + lineHeight / 2;

        drawStart = max(drawStart, 0);
        drawEnd = min(drawEnd, screenHeight - 1);

        // Distance shading

        float light =
            255.0f / (1.0f + correctedDistance * 0.18f);

        // Darken alternate wall direction

        if (wallSide == 1)
        {
            light *= 0.70f;
        }

        Uint8 shade = (Uint8)clamp(
            light,
            25.0f,
            255.0f
        );

        // Draw wall column

        SDL_SetRenderDrawColor(
            renderer,
            shade,
            shade,
            shade,
            255
        );

        SDL_RenderDrawLine(
            renderer,
            x,
            drawStart,
            x,
            drawEnd
        );
    }
}

// ==================== FLOOR AND CEILING ====================

void drawBackground(SDL_Renderer* renderer)
{
    // Ceiling

    SDL_Rect ceiling = {
        0,
        0,
        screenWidth,
        screenHeight / 2
    };

    SDL_SetRenderDrawColor(
        renderer,
        35,
        40,
        55,
        255
    );

    SDL_RenderFillRect(renderer, &ceiling);

    // Floor

    SDL_Rect floorRect = {
        0,
        screenHeight / 2,
        screenWidth,
        screenHeight / 2
    };

    SDL_SetRenderDrawColor(
        renderer,
        65,
        60,
        50,
        255
    );

    SDL_RenderFillRect(renderer, &floorRect);
}

// ==================== MINI MAP ====================

void drawMiniMap(SDL_Renderer* renderer)
{
    const int cellSize = 10;

    const int offsetX = 15;
    const int offsetY = 15;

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
            {
                SDL_SetRenderDrawColor(
                    renderer,
                    220,
                    220,
                    220,
                    255
                );
            }
            else
            {
                SDL_SetRenderDrawColor(
                    renderer,
                    35,
                    35,
                    35,
                    255
                );
            }

            SDL_RenderFillRect(renderer, &cell);
        }
    }

    // Player position

    float px = offsetX + playerX * cellSize;
    float py = offsetY + playerY * cellSize;

    SDL_SetRenderDrawColor(
        renderer,
        255,
        0,
        0,
        255
    );

    SDL_Rect player = {
        (int)px - 3,
        (int)py - 3,
        6,
        6
    };

    SDL_RenderFillRect(renderer, &player);

    // Player direction

    SDL_RenderDrawLine(
        renderer,
        (int)px,
        (int)py,
        (int)(px+ cosf(playerAngle) * 20),
        (int)(py + sinf(playerAngle) * 20)
    );
}

// ==================== MAIN ====================

int main()
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;



    if (!initSDL(window, renderer))
    {
        SDL_Quit();
        return 1;
    }
    SDL_SetRelativeMouseMode(SDL_TRUE);
    // Initialize maze

    for (auto& row : maze)
    {
        for (bool& cell : row)
        {
            cell = true;
        }
    }

    generateMaze(1, 1);

    // Start and exit

    maze[1][1] = false;
    maze[MAZE_SIZE - 2][MAZE_SIZE - 2] = false;

    bool running = true;

    SDL_Event event;

    Uint32 buttons;
    int mouseX, mouseY;

    Uint64 previousTime = SDL_GetPerformanceCounter();

    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    while (running)
    {
        // Delta time

        Uint64 currentTime = SDL_GetPerformanceCounter();

        float deltaTime =
            (float)(currentTime - previousTime) /
            SDL_GetPerformanceFrequency();

        previousTime = currentTime;

        deltaTime = min(deltaTime, 0.05f);

        // Events

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;

            if (
                event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE
            )
            {
                running = false;
            }

            // Rotation
            if (event.type == SDL_MOUSEMOTION)
            {
            int deltaX = event.motion.xrel;
            playerAngle += ROT_SPEED *deltaX;


             }
        }

        SDL_PumpEvents();








        // Normalize angle

        const float TWO_PI = 6.28318530f;

        playerAngle = fmodf(
            playerAngle + TWO_PI,
            TWO_PI
        );

        // Movement
        float moveX = 0.0f;
        float moveY = 0.0f;

        if (keys[SDL_SCANCODE_W])
        {
            moveX += cosf(playerAngle);
            moveY += sinf(playerAngle);
        }

        if (keys[SDL_SCANCODE_S])
        {
            moveX -= cosf(playerAngle);
            moveY -= sinf(playerAngle);
        }

        if (keys[SDL_SCANCODE_A])
        {
            moveX += cosf(playerAngle - M_PI / 2.0f);
            moveY += sinf(playerAngle - M_PI / 2.0f);
        }

        if (keys[SDL_SCANCODE_D])
        {
            moveX += cosf(playerAngle + M_PI / 2.0f);
            moveY += sinf(playerAngle + M_PI / 2.0f);
        }

        // Normalize movement
        float length = sqrtf(moveX * moveX + moveY * moveY);

        if (length > 0.0f)
        {
            moveX /= length;
            moveY /= length;
        }

        // Apply speed and deltaTime
        float dx = moveX * MOVE_SPEED * deltaTime;
        float dy = moveY * MOVE_SPEED * deltaTime;

        movePlayer(dx, dy);

        // Window size

        SDL_GetRendererOutputSize(
            renderer,
            &screenWidth,
            &screenHeight
        );

        // Rendering

        SDL_SetRenderDrawColor(
            renderer,
            0,
            0,
            0,
            255
        );

        SDL_RenderClear(renderer);

        drawBackground(renderer);

        drawWalls(renderer);

        drawMiniMap(renderer);

        SDL_RenderPresent(renderer);
    }

    // Cleanup

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
