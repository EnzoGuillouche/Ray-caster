#pragma once

#include <SDL3/SDL.h>
#include <stdbool.h>
#include <math.h>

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
    for (int i = 0; i < NUM_WALLS; i++)
    {
        if (is_on_ray(end_x, end_y, walls[i]))
        {
            return true;
        }
    }
    return false;
}

void displayTopDownWall(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    for (int i = 0; i < NUM_WALLS; i++)
    {
        SDL_FRect rect = (SDL_FRect){
            walls[i].x,
            walls[i].y,
            CELL_SIZE,
            CELL_SIZE};
        SDL_RenderFillRect(renderer, &rect);
    }
}

void displayTopDownPlayerFOV(SDL_Renderer *renderer)
{
    for (int i = player.faced_direction_angle_top_down_view - FOV / 2.0f; i < player.faced_direction_angle_top_down_view + FOV / 2.0f; i += FOV / 16)
    {
        float dir_x = cosf(i * (M_PI / 180.0f)) * 150;
        float dir_y = sinf(i * (M_PI / 180.0f)) * 150;
        if (detectWall(player.x + dir_x, player.y + dir_y))
        {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        }
        else
        {
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 128);
        }
        SDL_RenderLine(renderer, player.x + CELL_SIZE / 2.0f, player.y + CELL_SIZE / 2.0f, player.x + dir_x, player.y + dir_y);
    }
}

void displayTopDownPlayer(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_FRect rect = (SDL_FRect){
        player.x + CELL_SIZE/4.0f + CELL_SIZE/8.0f,
        player.y + CELL_SIZE/4.0f + CELL_SIZE/8.0f,
        CELL_SIZE/4.0f,
        CELL_SIZE/4.0f};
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