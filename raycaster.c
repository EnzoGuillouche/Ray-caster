#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>
#include <stdio.h>

#include "debug.h"
#include "top_down_view.h"
#include "fps_view.h"
#include "input.h"
#include "types.h"

int DEBUG = 0;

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

    if (DEBUG)
    {
        debug_print_map();
        debug_print_wall_info();
    }
}

int main(int argc, char *argv[])
{
    if (argc > 1 && strcmp(argv[1], "--debug") == 0)
    {
        printf("Debug mode enabled\n");
        DEBUG = 1;
    }

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *windowFPS = SDL_CreateWindow("FPS View", WIDTH, HEIGHT, SDL_WINDOW_ALWAYS_ON_TOP | SDL_WINDOW_BORDERLESS | SDL_WINDOW_INPUT_FOCUS | SDL_WINDOW_RESIZABLE);
    if (windowFPS == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create FPS window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_MaximizeWindow(windowFPS);
    SDL_GetWindowSize(windowFPS, &WIDTH, &HEIGHT);

    SDL_Window *windowTopDown = SDL_CreateWindow("Top Down View", CELL_SIZE * MAP_WIDTH, CELL_SIZE * MAP_HEIGHT, SDL_WINDOW_ALWAYS_ON_TOP | SDL_WINDOW_BORDERLESS);
    if (windowTopDown == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create minimap window: %s\n", SDL_GetError());
        SDL_DestroyWindow(windowFPS);
        SDL_Quit();
        return 1;
    }

    SDL_SetWindowPosition(windowTopDown, 0, 0);

    SDL_Surface *surfaceFPS = SDL_GetWindowSurface(windowFPS);
    if (surfaceFPS == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not get FPS window surface: %s\n", SDL_GetError());
        SDL_DestroyWindow(windowFPS);
        SDL_DestroyWindow(windowTopDown);
        SDL_Quit();
        return 1;
    }

    SDL_Surface *surfaceTopDown = SDL_GetWindowSurface(windowTopDown);
    if (surfaceTopDown == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not get TopDown window surface: %s\n", SDL_GetError());
        SDL_DestroySurface(surfaceFPS);
        SDL_DestroyWindow(windowFPS);
        SDL_DestroyWindow(windowTopDown);
        SDL_Quit();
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

        if (DEBUG)
        {
            debug_print_fps_view_info();
        }
    }

    SDL_DestroySurface(surfaceFPS);
    SDL_DestroySurface(surfaceTopDown);
    SDL_DestroyWindow(windowFPS);
    SDL_DestroyWindow(windowTopDown);
    SDL_Quit();
    return 0;
}