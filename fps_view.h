#pragma once

#include <SDL3/SDL.h>
#include <stdbool.h>
#include <math.h>

#include "types.h"

#define HEIGHT 800
#define WIDTH 800

float fov_rad = FOV * (M_PI / 180.0f);

void displayWall(Wall wall, SDL_Surface *surface)
{
    float dx = wall.x - player.x;
    float dy = wall.y - player.y;

    float distance = sqrtf(dx * dx + dy * dy);

    float angleToWall = atan2f(dy, dx);
    float angleDiff = angleToWall - player.faced_direction_angle;

    while (angleDiff > M_PI)
        angleDiff -= 2 * M_PI;
    while (angleDiff < -M_PI)
        angleDiff += 2 * M_PI;

    // FOV check
    if (fabs(angleDiff) > (FOV / 2.0f) * (M_PI / 180.0f))
        return;

    // Fix fish-eye
    distance *= cosf(angleDiff);

    float wall_height = (CELL_SIZE / distance) *
                        (WIDTH / (2.0f * tanf((FOV / 2.0f) * (M_PI / 180.0f))));
    float wall_width = wall_height;

    float screen_x = (angleDiff / (FOV * (M_PI / 180.0f))) * WIDTH + WIDTH / 2.0f;

    SDL_Rect rect = {
        screen_x - wall_width / 2.0f,
        HEIGHT / 2.0f - wall_height / 2.0f,
        wall_width,
        wall_height};

    SDL_FillSurfaceRect(surface, &rect, 0x0000FF);
}

void draw_fps_view(SDL_Surface *surface)
{
    for (int x = 0; x < WIDTH; x++)
    {
        float rayAngle = player.faced_direction_angle - (fov_rad / 2.0f) + ((float)x / WIDTH) * fov_rad;

        float rayDirX = cosf(rayAngle);
        float rayDirY = sinf(rayAngle);

        int hit = 0;
        float distance = 0.0f;

        while (!hit && distance < 1000.0f)
        {
            distance += 1.0f;

            float testX = player.x + rayDirX * distance;
            float testY = player.y + rayDirY * distance;

            int mapX = (int)(testX / CELL_SIZE);
            int mapY = (int)(testY / CELL_SIZE);

            if (mapX < 0 || mapX >= MAP_WIDTH || mapY < 0 || mapY >= MAP_HEIGHT)
            {
                hit = 1;
                distance = 1000.0f;
            }
            else if (map[mapY][mapX] == 1)
            {
                hit = 1;
            }
        }

        float angleDiff = rayAngle - player.faced_direction_angle;
        distance *= cosf(angleDiff);

        float wall_height = (CELL_SIZE / distance) *
                            (WIDTH / (2.0f * tanf(fov_rad / 2.0f)));

        SDL_Rect column = {
            x,
            HEIGHT / 2 - wall_height / 2,
            1,
            wall_height};

        SDL_FillSurfaceRect(surface, &column, 0x0000FF);
    }
}