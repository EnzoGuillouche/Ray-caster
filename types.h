#pragma once

#define CELL_SIZE 64
#define NUM_WALLS 12
#define FOV 60.0f
#define PLAYER_MOVE_SPEED 5.0f
#define PLAYER_ROTATE_SPEED 5.0f

typedef struct Player
{
    float x, y;
    float faced_direction_angle;
} Player;

Player player = {
    1.5f * CELL_SIZE + CELL_SIZE / 2.0f,
    2.5f * CELL_SIZE + CELL_SIZE / 2.0f,
    90.0f * (M_PI / 180.0f)};

typedef struct Wall
{
    float x, y;
} Wall;

Wall walls[NUM_WALLS];

#define MAP_WIDTH 5
#define MAP_HEIGHT 5

int map[MAP_HEIGHT][MAP_WIDTH] = {
    {1, 0, 1, 0, 0},
    {1, 0, 1, 0, 0},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 1, 1},
    {1, 1, 0, 0, 1}};