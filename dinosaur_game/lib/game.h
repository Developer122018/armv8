/*
 * Helper functions and macros used during a game.
 */

#pragma once

#include "app_types.h"

#define PLAYER_TEXTURE "res/dragon.png"
#define PLAYER_X 100
#define JUMP_VELOCITY 150
#define GRAVITY (98.1 * 3)

#define FLOOR 55
#define CEILING (GetScreenHeight() - 25)
#define DEFAULT_OBSTACLE_CAP 10
#define SPAWN_TIME() (rand() % 5 + 1)
#define RAND_HEIGHT() (FLOOR + (rand() % (CEILING - FLOOR)))

#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define MIN(x, y) ((x) < (y) ? (x) : (y))

void setup_game(struct game* game);
void kill_player(struct screen* screen);
