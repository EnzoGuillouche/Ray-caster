#pragma once

#define CELL_SIZE 64
int NUM_WALLS;
#define MAP_WIDTH 7
#define MAP_HEIGHT 9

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