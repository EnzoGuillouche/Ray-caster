#pragma once

#include <SDL3/SDL.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MINIMAP_CELL_SIZE 4
#define MINIMAP_SIZE MINIMAP_CELL_SIZE *CELL_SIZE
#define MINIMAP_RESIZING_DETECTION 2

int MINIMAP_OFFSET_X = 0;
int MINIMAP_OFFSET_Y = 0;

#include "types.h"

void displayTopDownPlayerFOV(SDL_Renderer *renderer)
{
    for (int i = player.faced_direction_angle_top_down_view - FOV / 2.0f; i < player.faced_direction_angle_top_down_view + FOV / 2.0f; i += FOV / 64)
    {
        float dir_x = cosf(i * (M_PI / 180.0f)) * 75;
        float dir_y = sinf(i * (M_PI / 180.0f)) * 75;

        float player_x = player.x + CELL_SIZE / 2.0f - MINIMAP_OFFSET_X * CELL_SIZE;
        float player_y = player.y + CELL_SIZE / 2.0f - MINIMAP_OFFSET_Y * CELL_SIZE;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 128);
        SDL_RenderLine(renderer, player_x, player_y, player_x + dir_x, player_y + dir_y);
    }
}

void redimensionMinimap()
{
    if (player.x - MINIMAP_OFFSET_X * CELL_SIZE > CELL_SIZE * (MINIMAP_CELL_SIZE - MINIMAP_RESIZING_DETECTION))
        MINIMAP_OFFSET_X++;
    else if (player.x - MINIMAP_OFFSET_X * CELL_SIZE < (CELL_SIZE * MINIMAP_RESIZING_DETECTION) / 2)
        MINIMAP_OFFSET_X--;
    if (player.y - MINIMAP_OFFSET_Y * CELL_SIZE > CELL_SIZE * (MINIMAP_CELL_SIZE - MINIMAP_RESIZING_DETECTION))
        MINIMAP_OFFSET_Y++;
    else if (player.y - MINIMAP_OFFSET_Y * CELL_SIZE < (CELL_SIZE * MINIMAP_RESIZING_DETECTION) / 2)
        MINIMAP_OFFSET_Y--;

    // boudaries
    if (MINIMAP_OFFSET_X < 0)
        MINIMAP_OFFSET_X = 0;
    if (MINIMAP_OFFSET_Y < 0)
        MINIMAP_OFFSET_Y = 0;
    if (MINIMAP_OFFSET_X > MAP_WIDTH - MINIMAP_CELL_SIZE)
        MINIMAP_OFFSET_X = MAP_WIDTH - MINIMAP_CELL_SIZE;
    if (MINIMAP_OFFSET_Y > MAP_HEIGHT - MINIMAP_CELL_SIZE)
        MINIMAP_OFFSET_Y = MAP_HEIGHT - MINIMAP_CELL_SIZE;
}

void displayTopDownWall(SDL_Renderer *renderer)
{
    redimensionMinimap();
    for (int i = 0; i < NUM_WALLS; i++)
    {
        // Check if wall is within minimap boundaries
        int minX = MINIMAP_OFFSET_X * CELL_SIZE;
        int maxX = MINIMAP_SIZE + MINIMAP_OFFSET_X * CELL_SIZE;
        int minY = MINIMAP_OFFSET_Y * CELL_SIZE;
        int maxY = MINIMAP_SIZE + MINIMAP_OFFSET_Y * CELL_SIZE;

        if (walls[i].x + CELL_SIZE > minX && walls[i].x < maxX &&
            walls[i].y + CELL_SIZE > minY && walls[i].y < maxY)
        {
            SDL_FRect rect = (SDL_FRect){
                walls[i].x - MINIMAP_OFFSET_X * CELL_SIZE,
                walls[i].y - MINIMAP_OFFSET_Y * CELL_SIZE,
                CELL_SIZE,
                CELL_SIZE};

            Uint8 r = walls[i].color >> 16;
            Uint8 g = walls[i].color >> 8;
            Uint8 b = walls[i].color;
            SDL_SetRenderDrawColor(renderer, r, g, b, 0xFF);
            SDL_RenderFillRect(renderer, &rect);
        }
    }
}

void displayTopDownPlayer(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_FRect rect = (SDL_FRect){
        player.x + PLAYER_WIDTH + PLAYER_WIDTH / 2 - MINIMAP_OFFSET_X * CELL_SIZE,
        player.y + PLAYER_WIDTH + PLAYER_WIDTH / 2 - MINIMAP_OFFSET_Y * CELL_SIZE,
        PLAYER_WIDTH,
        PLAYER_WIDTH};
    SDL_RenderFillRect(renderer, &rect);
}

void top_down_view(SDL_Window *window)
{
    SDL_Renderer *renderer = SDL_GetRenderer(window);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    displayTopDownWall(renderer);
    displayTopDownPlayer(renderer);
    displayTopDownPlayerFOV(renderer);

    if (DEBUG)
        debug_print_fps_info(renderer);

    SDL_RenderPresent(renderer);
}