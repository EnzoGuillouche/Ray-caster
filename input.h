#pragma once

#include <SDL3/SDL.h>
#include <math.h>

#include "map.h"
#include "types.h"

void prevent_player_from_getting_oob()
{
    if (player.x < 0)
        player.x = 0;
    if (player.y < 0)
        player.y = 0;
    if (player.x + CELL_SIZE > MAP_WIDTH * CELL_SIZE)
        player.x = MAP_WIDTH * CELL_SIZE - CELL_SIZE;
    if (player.y + CELL_SIZE > MAP_HEIGHT * CELL_SIZE)
        player.y = MAP_HEIGHT * CELL_SIZE - CELL_SIZE;
}

bool input_checker(SDL_Event event, int *numkeys)
{
    SDL_PumpEvents();
    const bool *key_states = SDL_GetKeyboardState(numkeys);

    if (event.type == SDL_EVENT_KEY_DOWN)
    {
        if (event.key.key == SDLK_ESCAPE)
            return true;
        
        if (key_states[SDL_SCANCODE_W])
        {
            player.x += cosf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
            player.y += sinf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
        }
        if (key_states[SDL_SCANCODE_S])
        {
            player.x -= cosf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
            player.y -= sinf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
        }
        if (key_states[SDL_SCANCODE_A]) 
        {
            player.faced_direction_angle -= PLAYER_ROTATE_SPEED * (M_PI / 180.0f);
            player.faced_direction_angle_top_down_view -= PLAYER_ROTATE_SPEED;
        }
        if (key_states[SDL_SCANCODE_D])
        {
            player.faced_direction_angle += PLAYER_ROTATE_SPEED * (M_PI / 180.0f);
            player.faced_direction_angle_top_down_view += PLAYER_ROTATE_SPEED;
        }
    }

    prevent_player_from_getting_oob();
    return false;
}