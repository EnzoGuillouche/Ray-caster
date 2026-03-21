#pragma once

#define CELL_SIZE 64
#define MAP_WIDTH 7
#define MAP_HEIGHT 9
#define NUM_WALLS (MAP_WIDTH * MAP_HEIGHT) // worst case scenario

int map[MAP_HEIGHT][MAP_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 1, 1},
    {1, 0, 1, 0, 0, 1, 1},
    {1, 0, 1, 0, 0, 1, 1},
    {1, 0, 0, 1, 0, 0, 1},
    {1, 0, 0, 1, 1, 0, 1},
    {1, 1, 0, 0, 1, 0, 1},
    {1, 1, 1, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1}
};

// int map[MAP_HEIGHT][MAP_WIDTH] = {
//     {1, 0, 1, 0, 0},
//     {1, 0, 1, 0, 0},
//     {1, 0, 0, 1, 0},
//     {1, 0, 0, 1, 1},
//     {1, 1, 0, 0, 1}};