#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "types.h"

void debug_print_player_info(Player *player)
{
    printf("Player position: (%.2f, %.2f)\n", player->x, player->y);
    printf("Player facing angle: %.2f degrees\n", player->faced_direction_angle);
}

void debug_print_wall_info()
{
    printf("Walls:\n");
    for (int i = 0; i < NUM_WALLS; i++)
    {
        if (walls[i].x != 0 || walls[i].y != 0)
        {
            printf("Wall %d: (%.2f, %.2f)\n", i, walls[i].x, walls[i].y);
        }
    }
}

void debug_print_map()
{
    printf("Map:\n");
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            printf("%d ", map[y][x]);
        }
        printf("\n");
    }
}

void debug_print_fps_view_info()
{
    printf("Performance Frequency: %llu\n", (unsigned long long)SDL_GetPerformanceFrequency());
    Uint64 last_counter = 0;
    Uint64 last_frequency = SDL_GetPerformanceFrequency();

    if (last_counter == 0)
    {
        last_counter = SDL_GetPerformanceCounter();
    }
    else
    {
        Uint64 current_counter = SDL_GetPerformanceCounter();
        double delta_time = (double)(current_counter - last_counter) / last_frequency;
        printf("Frame time: %.2f ms (%.1f FPS)\n", delta_time * 1000, 1.0 / delta_time);
        last_counter = current_counter;
    }
    printf("Performance Counter: %llu\n", (unsigned long long)SDL_GetPerformanceCounter());
}