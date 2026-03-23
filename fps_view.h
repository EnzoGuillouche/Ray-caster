#pragma once

#include <SDL3/SDL.h>
#include <stdbool.h>
#include <math.h>

#include "types.h"

int HEIGHT = 800;
int WIDTH = 800;

void draw_fps_view(SDL_Surface *surface)
{
    float fov_rad = FOV * (M_PI / 180.0f);

    for (float x = 0; x < WIDTH; x++)
    {
        float rayAngle = player.faced_direction_angle - (fov_rad / 2.0f) + (x / WIDTH) * fov_rad;

        float rayDirX = cosf(rayAngle);
        float rayDirY = sinf(rayAngle);

        int hit = 0;
        float distance = 0.0f;

        while (!hit && distance < 1000.0f)
        {
            distance += 0.1f;

            float testX = player.x + CELL_SIZE / 2.0f + rayDirX * distance;
            float testY = player.y + CELL_SIZE / 2.0f + rayDirY * distance;

            int mapX = (int)(testX / CELL_SIZE);
            int mapY = (int)(testY / CELL_SIZE);

            if (mapX < 0 || mapX >= MAP_WIDTH || mapY < 0 || mapY >= MAP_HEIGHT)
            {
                hit = 1;
                distance = 1000.0f;
            }
            else if (map[mapY][mapX] != 0)
            {
                hit = map[mapY][mapX];
            }
        }

        if (distance >= 1000.0f) // prevent rendering of distant walls (which dont actually exist, but yes)
        {
            continue;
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

        SDL_FillSurfaceRect(surface, &column, map_colors[hit - 1]);
    }
}