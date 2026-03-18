#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>
#include <stdio.h>

#include "top_down_view.h"
#include "fps_view.h"
#include "input.h"
#include "types.h"

void init_walls()
{
    int walls_index = 0;
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (map[y][x] != 0)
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
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *windowFPS = SDL_CreateWindow("FPS View", WIDTH, HEIGHT, SDL_WINDOW_INPUT_FOCUS);;
    SDL_Window *windowTopDown = SDL_CreateWindow("Top Down View", CELL_SIZE * MAP_WIDTH, CELL_SIZE * MAP_HEIGHT, SDL_WINDOW_BORDERLESS);;
    SDL_Surface *surfaceFPS = NULL;
    SDL_Surface *surfaceTopDown = NULL;

    SDL_SetWindowPosition(windowTopDown, 0, 0);

    if (windowTopDown == NULL || windowFPS == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    surfaceFPS = SDL_GetWindowSurface(windowFPS);
    surfaceTopDown = SDL_GetWindowSurface(windowTopDown);
    if (surfaceTopDown == NULL || surfaceFPS == NULL)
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
            int numkeys = 0;
            done = input_checker(event, &numkeys);

            if (event.type == SDL_EVENT_QUIT)
            {
                done = 1;
            }
        }
        SDL_Delay(16); // ~60 FPS

        SDL_FillSurfaceRect(surfaceFPS, NULL, 0x000000);
        draw_fps_view(surfaceFPS);
        SDL_UpdateWindowSurface(windowFPS);

        top_down_view(windowTopDown);
    }

    SDL_DestroyWindow(windowFPS);
    SDL_DestroyWindow(windowTopDown);
    SDL_Quit();
    return 0;
}