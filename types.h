#pragma once

#include "map.h"

#define FOV 90.0f
#define PLAYER_MOVE_SPEED 5.0f
#define PLAYER_ROTATE_SPEED 5.0f

typedef struct Player
{
    float x, y;
    float faced_direction_angle;
} Player;

Player player = {
    1.0f * CELL_SIZE + CELL_SIZE / 2.0f,
    2.0f * CELL_SIZE + CELL_SIZE / 2.0f,
    45.0f};

typedef struct Wall
{
    float x, y;
} Wall;

Wall walls[NUM_WALLS];
