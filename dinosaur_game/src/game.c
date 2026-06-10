#include "../lib/drawers.h"
#include "../lib/vector.h"

#define JUMP_VELOCITY 150
#define GRAVITY (98.1 * 3)

#define FLOOR 55
#define CEILING (GetScreenHeight() - 25)
#define SPAWN_TIME() (rand() % 5 + 1)
#define RAND_HEIGHT() (FLOOR + (rand() % (CEILING - FLOOR)))
