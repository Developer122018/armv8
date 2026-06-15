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
    struct background bg = {LoadTexture("assets/sprites/background.png"),LoadTexture("assets/sprites/background.png")};

    screen.game.start_time = time(NULL);
    FILE* level = NULL; // Level select screen must be reached before game screen
    Font font = LoadFontEx("fonts/SpaceMono-Regular.ttf", 32, 0, 250);
    screen.font = font;

    InitAudioDevice();
    Music music = LoadMusicStream("assets/music/bgm.mp3");
    if (music.stream.buffer==NULL) {
        printf("ERROR: Music file could not be loaded! Check your file path.\n");
    } else {
        printf("SUCCESS: Music loaded perfectly.\n");
        PlayMusicStream(music);
    }
    
    while (!WindowShouldClose()) {
        UpdateMusicStream(music);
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
                draw_level_selector(&screen, &level);
                break;
            case GAME_SCREEN:
                draw_game(&screen, level,&bg);
                break;
            case WIN_SCREEN:
                draw_win_screen(&screen);
                break;
        }
        EndDrawing();
    }

    UnloadMusicStream(music);   
    CloseAudioDevice();                    

    UnloadFont(font);
    UnloadTexture(bg.bg_layer1);
    UnloadTexture(bg.bg_layer2);
    CloseWindow();
    return 0;
}
