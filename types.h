#pragma once

#include "map.h"

#define FOV 90.0f
#define PLAYER_MOVE_SPEED 5.0f
#define PLAYER_ROTATE_SPEED 5.0f

typedef struct Player
{
    float x, y;
    float faced_direction_angle;
    float faced_direction_angle_top_down_view;
} Player;

Player player = {
    1.0f * CELL_SIZE + CELL_SIZE / 2.0f,
    2.0f * CELL_SIZE + CELL_SIZE / 2.0f,
    45.0f, 65.0f};

typedef struct Wall
{
    float x, y;
} Wall;

Wall walls[MAP_WIDTH * MAP_HEIGHT]; // worst case scenario
