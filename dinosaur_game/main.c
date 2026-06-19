#include "lib/drawers.h"
#include "lib/app_types.h"
#include "lib/game.h"

#include "raylib.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

struct virtual_screen vs = {0, 0, 0};

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(VIRTUAL_W, VIRTUAL_H, "Dinosaur Game (Rawrr)");
    RenderTexture2D virtual_window = LoadRenderTexture(VIRTUAL_W, VIRTUAL_H);
    SetTextureFilter(virtual_window.texture, TEXTURE_FILTER_BILINEAR); // Smooth upscaling

    struct screen screen = { MENU, { 0, 0 }, 0, { 0 } };
    struct background bg = {LOAD_TEXTURE("background.png"),LOAD_TEXTURE("background.png")};
    Font font = LoadFontEx("fonts/SpaceMono-Regular.ttf", 32, 0, 250);
    screen.font = font;
    FILE* level = NULL; // Level select screen must be reached before game screen

    InitAudioDevice();
    Music music = LoadMusicStream("assets/music/bgm.mp3");
    if (music.stream.buffer==NULL) {
        printf("ERROR: Music file could not be loaded! Check your file path.\n");
    } else {
        printf("SUCCESS: Music loaded perfectly.\n");
        PlayMusicStream(music);
    }

    // Open the highscore file and read highscore
    FILE* score_file = fopen("assets/highscore/highscore.txt", "r+");
    if (score_file == NULL) {
        printf("Error: Could not open file to save high score.\n");
    }
    fscanf(score_file, "%f", &screen.score_board.high_score );
    fclose(score_file);

    while (!WindowShouldClose()) {
        UpdateMusicStream(music);

        // Draw everything to virtual screen
        BeginTextureMode(virtual_window);
        switch (screen.view) {
            case MENU:
                draw_menu(&screen);
                break;
            case DEATH_SCREEN:
                draw_death_screen(&screen, level, score_file);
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
        EndTextureMode();

        // Update virtual screen to actual screen mapping
        vs.scale = fminf((float)GetScreenWidth() / (float)VIRTUAL_W, (float)GetScreenHeight() / (float)VIRTUAL_H);
        vs.x_offset = ((float)GetScreenWidth() - VIRTUAL_W * vs.scale) / 2.0f;
        vs.y_offset = ((float)GetScreenHeight() - VIRTUAL_H * vs.scale) / 2.0f;

        // Map virtual screen onto actual screen
        BeginDrawing();
        ClearBackground(BLACK);
        Rectangle src = { 0, VIRTUAL_H, VIRTUAL_W, -VIRTUAL_H };
        Rectangle dest = { vs.x_offset, vs.y_offset, VIRTUAL_W * vs.scale, VIRTUAL_H * vs.scale };
        DrawTexturePro(virtual_window.texture, src, dest, (Vector2){0, 0}, 0.0f, WHITE);
        EndDrawing();
    }

    // Update highscore file with new highscore 
    score_file = fopen("assets/highscore/highscore.txt", "w");
    fprintf(score_file, "%f", screen.score_board.high_score);
    fclose(score_file);

    UnloadMusicStream(music);   
    CloseAudioDevice();

    UnloadFont(font);
    UnloadTexture(bg.bg_layer1);
    UnloadTexture(bg.bg_layer2);
    CloseWindow();
    return 0;
}
