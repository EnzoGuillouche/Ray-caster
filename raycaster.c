#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>
#include <stdio.h>

#include "top_down_view.h"
#include "types.h"

#define TOP_DOWN_VIEW 1

#define HEIGHT 800
#define WIDTH 800
#define MAP_WIDTH 5
#define MAP_HEIGHT 5

int map[MAP_HEIGHT][MAP_WIDTH] = {
    {1, 0, 1, 0, 0},
    {1, 0, 1, 0, 0},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 1, 1},
    {1, 1, 0, 0, 1}};

void init_walls()
{
    int walls_index = 0;
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (map[y][x] == 1)
            {
                walls[walls_index].x = x * CELL_SIZE + CELL_SIZE / 2.0f;
                walls[walls_index].y = y * CELL_SIZE + CELL_SIZE / 2.0f;
                walls_index++;
            }
        }
    }
}

void displayWall(float distance, SDL_Surface *surface)
{
    SDL_Rect rect = {0 + distance / 2.0f, 0 + distance / 2.0f, WIDTH - 2 * distance, HEIGHT - 2 * distance};
    SDL_FillSurfaceRect(surface, &rect, 0xFF0000);
}

float calculateDistanceToWall(Wall wall)
{
    float dx = wall.x - player.x;
    float dy = wall.y - player.y;
    float distance = sqrtf(dx * dx + dy * dy);
    return distance;
}

int main()
{

    SDL_Window *window = NULL;
    SDL_Surface *surface = NULL;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow("Raycaster", WIDTH, HEIGHT, 0);

    if (window == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    surface = SDL_GetWindowSurface(window);
    if (surface == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not get window surface: %s\n", SDL_GetError());
        return 1;
    }

    init_walls();

    int done = 0;
    while (done == 0)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            // INPUT
            if (event.type == SDL_EVENT_QUIT)
            {
                done = 1;
            }

            if (event.type == SDL_EVENT_KEY_DOWN)
            {
                switch (event.key.key)
                {
                    case SDLK_ESCAPE:
                        done = 1;
                        break;
                    case SDLK_W:
                        player.x += cosf(player.faced_direction_angle * (M_PI / 180.0f)) * 5.0f;
                        player.y += sinf(player.faced_direction_angle * (M_PI / 180.0f)) * 5.0f;
                        break;
                    case SDLK_S:
                        player.x -= cosf(player.faced_direction_angle * (M_PI / 180.0f)) * 5.0f;
                        player.y -= sinf(player.faced_direction_angle * (M_PI / 180.0f)) * 5.0f;
                        break;
                    case SDLK_A:
                        player.faced_direction_angle -= 5.0f;
                        break;
                    case SDLK_D:
                        player.faced_direction_angle += 5.0f;
                        break;
                }
            }
            
        }
        SDL_Delay(16); // ~60 FPS

        if (TOP_DOWN_VIEW)
        {
            top_down_view(window);
            continue;
        }

        Wall target_wall = walls[1];
        // Wall target_wall = walls[3];
        float distance = calculateDistanceToWall(target_wall);

        SDL_FillSurfaceRect(surface, NULL, 0x000000);
        displayWall(distance, surface);
        SDL_UpdateWindowSurface(window);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}