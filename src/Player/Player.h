#pragma once

#include <SDL.h>

bool canMove(float x, float y);
void movePlayer(float dx, float dy);
void rotatePlayer(int mouseDeltaX);
void updatePlayer(const Uint8* keys, float deltaTime);
