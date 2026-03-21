#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

int DEBUG = 0;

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

Uint64 current_counter = 0;
double delta_time = 0.0;
double fps = 0.0;

void debug_update_fps_info()
{
    static Uint64 last_counter = 0;
    static Uint64 frequency = 0;

    if (frequency == 0)
    {
        frequency = SDL_GetPerformanceFrequency();
    }
    if (last_counter == 0)
    {
        last_counter = SDL_GetPerformanceCounter();
        return;
    }

    // Calculate elapsed time and FPS
    current_counter = SDL_GetPerformanceCounter();
    delta_time = (double)(current_counter - last_counter) / frequency;
    fps = 1.0 / delta_time;

    last_counter = current_counter;
}

void debug_print_fps_info(SDL_Renderer *renderer)
{
    debug_update_fps_info();
    char *fps_text = (char *)malloc(20);
    snprintf(fps_text, 20, "FPS: %.1f", fps);
    SDL_RenderDebugText(renderer, 10, 10, fps_text);
    free(fps_text);
}