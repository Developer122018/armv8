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
#define OBSTACLE_INITIAL_X (GetScreenWidth() - 50)
#define RAND_HEIGHT() (FLOOR + (rand() % (CEILING - FLOOR)))

#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define MIN(x, y) ((x) < (y) ? (x) : (y))

// Sets game.next_spawn and game.next_obstacle
// If in infinite mode, sets a random next obstacle. Otherwise, parses the level file.
void set_next_obstacle(struct game* game, FILE* level);

// Initialise game elements e.g. obstacles vector, score, player. First obstacle depends on level.
void setup_game(struct game* game, FILE* level);

// Uninitialise game elements and move to death screen
void end_game(struct screen* screen, char* msg);
