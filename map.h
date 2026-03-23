#pragma once

#define CELL_SIZE 64
#define PLAYER_WIDTH CELL_SIZE / 4.0f
#define MAP_WIDTH 7
#define MAP_HEIGHT 9
#define NUM_WALLS (MAP_WIDTH * MAP_HEIGHT) // worst case scenario

int map[MAP_HEIGHT][MAP_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1},
    {4, 0, 0, 0, 1, 1, 3},
    {4, 0, 2, 0, 0, 1, 3},
    {4, 0, 2, 0, 0, 1, 3},
    {4, 0, 0, 2, 0, 0, 3},
    {4, 0, 0, 2, 2, 0, 3},
    {4, 1, 0, 0, 2, 0, 3},
    {4, 1, 1, 0, 0, 0, 3},
    {1, 1, 1, 1, 1, 1, 1}
};

Uint32 map_colors[] = {
    0x0000FF,
    0xFF00FF,
    0xFFFF00,
    0x00FFFF
};

// int map[MAP_HEIGHT][MAP_WIDTH] = {
//     {1, 0, 1, 0, 0},
//     {1, 0, 1, 0, 0},
//     {1, 0, 0, 1, 0},
//     {1, 0, 0, 1, 1},
//     {1, 1, 0, 0, 1}};