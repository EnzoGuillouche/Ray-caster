#pragma once

#define CELL_SIZE 64
#define NUM_WALLS 12
#define FOV 60.0f

typedef struct Player
{
    float x, y;
    float faced_direction_angle;
} Player;

Player player = {
    1.5f * CELL_SIZE + CELL_SIZE / 2.0f,
    2.5f * CELL_SIZE + CELL_SIZE / 2.0f,
    0.0f};

typedef struct Wall
{
    float x, y;
} Wall;

Wall walls[NUM_WALLS];