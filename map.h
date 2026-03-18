#pragma once

#define CELL_SIZE 64
#define NUM_WALLS 12
#define MAP_WIDTH 5
#define MAP_HEIGHT 5

int map[MAP_HEIGHT][MAP_WIDTH] = {
    {1, 0, 1, 0, 0},
    {1, 0, 1, 0, 0},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 1, 1},
    {1, 1, 0, 0, 1}};