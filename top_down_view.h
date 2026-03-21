#pragma once

#include <SDL3/SDL.h>
#include <stdbool.h>
#include <math.h>

#define MINIMAP_CELL_SIZE 4
#define MINIMAP_SIZE MINIMAP_CELL_SIZE * CELL_SIZE

int MINIMAP_OFFSET_X = 0;
int MINIMAP_OFFSET_Y = 0;

#include "types.h"

bool is_on_ray(float end_x, float end_y, Wall wall)
{
    float dx = end_x - player.x;
    float dy = end_y - player.y;

    float length = sqrtf(dx * dx + dy * dy);
    dx /= length;
    dy /= length;

    float wx = wall.x - player.x;
    float wy = wall.y - player.y;

    float projection = wx * dx + wy * dy;

    if (projection < 0 || projection > length)
        return false;

    float closest_x = player.x + projection * dx;
    float closest_y = player.y + projection * dy;

    float dist = sqrtf((wall.x - closest_x) * (wall.x - closest_x) +
                       (wall.y - closest_y) * (wall.y - closest_y));

    return dist < CELL_SIZE / 2.0f;
}

bool detectWall(float end_x, float end_y)
{
    for (int i = 0; i < NUM_WALLS; i++) // can be optimized by checking only nearby walls
    {
        if (is_on_ray(end_x, end_y, walls[i]))
        {
            return true;
        }
    }
    return false;
}

void displayTopDownPlayerFOV(SDL_Renderer *renderer)
{
    for (int i = player.faced_direction_angle_top_down_view - FOV / 2.0f; i < player.faced_direction_angle_top_down_view + FOV / 2.0f; i += FOV / 16)
    {
        float dir_x = cosf(i * (M_PI / 180.0f)) * 150;
        float dir_y = sinf(i * (M_PI / 180.0f)) * 150;
        if (detectWall(player.x - MINIMAP_OFFSET_X * CELL_SIZE + dir_x, player.y - MINIMAP_OFFSET_Y * CELL_SIZE + dir_y))
        {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        }
        else
        {
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 128);
        }

        float player_x = player.x + CELL_SIZE / 2.0f - MINIMAP_OFFSET_X * CELL_SIZE;
        float player_y = player.y + CELL_SIZE / 2.0f - MINIMAP_OFFSET_Y * CELL_SIZE;

        SDL_RenderLine(renderer, player_x, player_y, player_x + dir_x, player_y + dir_y);
    }
}

void redimensionMinimap()
{
    if (player.x - MINIMAP_OFFSET_X * CELL_SIZE > CELL_SIZE * (MINIMAP_CELL_SIZE - 1))
        MINIMAP_OFFSET_X++;
    else if (player.x - MINIMAP_OFFSET_X * CELL_SIZE < CELL_SIZE)
        MINIMAP_OFFSET_X--;
    if (player.y - MINIMAP_OFFSET_Y * CELL_SIZE > CELL_SIZE * (MINIMAP_CELL_SIZE - 1))
        MINIMAP_OFFSET_Y++;
    else if (player.y - MINIMAP_OFFSET_Y * CELL_SIZE < CELL_SIZE)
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
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    for (int i = 0; i < NUM_WALLS; i++)
    {
        if (walls[i].x < MINIMAP_SIZE + MINIMAP_OFFSET_X * CELL_SIZE && walls[i].y < MINIMAP_SIZE + MINIMAP_OFFSET_Y * CELL_SIZE)
        {
            SDL_FRect rect = (SDL_FRect){
                walls[i].x - MINIMAP_OFFSET_X * CELL_SIZE,
                walls[i].y - MINIMAP_OFFSET_Y * CELL_SIZE,
                CELL_SIZE,
                CELL_SIZE};
            SDL_RenderFillRect(renderer, &rect);
        }
        
    }
}

void displayTopDownPlayer(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    int i = CELL_SIZE / 4.0f;
    SDL_FRect rect = (SDL_FRect){
        player.x + i + i / 2 - MINIMAP_OFFSET_X * CELL_SIZE,
        player.y + i + i / 2 - MINIMAP_OFFSET_Y * CELL_SIZE,
        i,
        i};
    SDL_RenderFillRect(renderer, &rect);
}

void top_down_view(SDL_Window *window)
{
    SDL_Renderer *renderer = SDL_GetRenderer(window);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    displayTopDownWall(renderer);
    displayTopDownPlayer(renderer);
    // displayTopDownPlayerFOV(renderer);

    if (DEBUG)
        debug_print_fps_info(renderer);

    SDL_RenderPresent(renderer);
}