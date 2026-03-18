#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>
#include <stdio.h>

#include "top_down_view.h"
#include "fps_view.h"
#include "input.h"
#include "types.h"

#define TOP_DOWN_VIEW 0

void init_walls()
{
    int walls_index = 0;
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (map[y][x] == 1)
            {
                walls[walls_index].x = x * CELL_SIZE;
                walls[walls_index].y = y * CELL_SIZE;
                walls_index++;
            }
        }
    }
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

            done = input_checker(TOP_DOWN_VIEW, event);

            if (event.type == SDL_EVENT_QUIT)
            {
                done = 1;
            }
        }
        SDL_Delay(16); // ~60 FPS

        if (TOP_DOWN_VIEW)
        {
            top_down_view(window);
            continue;
        }

        SDL_FillSurfaceRect(surface, NULL, 0x000000);
        draw_fps_view(surface);
        SDL_UpdateWindowSurface(window);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}