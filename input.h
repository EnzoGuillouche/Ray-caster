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

bool input_checker(int TOP_DOWN_VIEW, SDL_Event event)
{

    if (TOP_DOWN_VIEW)
    {
        if (event.type == SDL_EVENT_KEY_DOWN)
        {
            switch (event.key.key)
            {
            case SDLK_ESCAPE:
                return true;
            case SDLK_W:
                player.x += cosf(player.faced_direction_angle * (M_PI / 180.0f)) * PLAYER_MOVE_SPEED;
                player.y += sinf(player.faced_direction_angle * (M_PI / 180.0f)) * PLAYER_MOVE_SPEED;
                break;
            case SDLK_S:
                player.x -= cosf(player.faced_direction_angle * (M_PI / 180.0f)) * PLAYER_MOVE_SPEED;
                player.y -= sinf(player.faced_direction_angle * (M_PI / 180.0f)) * PLAYER_MOVE_SPEED;
                break;
            case SDLK_A:
                player.faced_direction_angle -= PLAYER_ROTATE_SPEED;
                break;
            case SDLK_D:
                player.faced_direction_angle += PLAYER_ROTATE_SPEED;
                break;
            }
        }
    }
    else
    {
        if (event.type == SDL_EVENT_KEY_DOWN)
        {
            switch (event.key.key)
            {
            case SDLK_ESCAPE:
                return true;
            case SDLK_W:
                player.x += cosf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
                player.y += sinf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
                break;
            case SDLK_S:
                player.x -= cosf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
                player.y -= sinf(player.faced_direction_angle) * PLAYER_MOVE_SPEED;
                break;
            case SDLK_A:
                player.faced_direction_angle -= PLAYER_ROTATE_SPEED * (M_PI / 180.0f);
                break;
            case SDLK_D:
                player.faced_direction_angle += PLAYER_ROTATE_SPEED * (M_PI / 180.0f);
                break;
            }
        }
    }
    prevent_player_from_getting_oob();
    return false;
}