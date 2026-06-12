#include "lib/drawers.h"
#include "lib/app_types.h"

#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {
    InitWindow(800, 450, "Dinosaur Game (Rawrr)");
    struct screen screen = { MENU, { 0, 0 }, 0, { 0 } };
    screen.game.start_time = time(NULL);
    while (!WindowShouldClose()) {
        BeginDrawing();
        switch (screen.view) {
            case MENU:
            screen.game.start_time = time(NULL);
                draw_menu(&screen);
                break;
            case DEATH_SCREEN:
                draw_death_screen(&screen);
                break;
            case LEVEL_SELECT:
                draw_level_selector(&screen);
                break;
            case GAME_SCREEN:
                draw_game(&screen);
                break;
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
