#include "../lib/drawers.h"
#include "../lib/vector.h"
#include "../lib/game.h"

#include "raylib.h"

#include <stdbool.h>
#include <stdio.h>
#include <time.h>

void draw_game(struct screen *screen) {
    // C doesn't know the pointers are compatible since vector() produces
    // an anonymous struct, so it'll complain (but we know they are the same).
    obstacle_vec* obstacles = &screen->game.obstacles;
    struct player* player = &screen->game.player;

    ClearBackground(LIGHTGRAY); // TODO background image?

    // Draw player.
    DrawTextureEx(
        player->sprite,
        (Vector2) { player->pos_x, GetScreenHeight() - player->pos_y },
        MAX(MIN(player->velocity_y * -0.25, 45), -45),
        1,
        WHITE
    );

    // Put the player at the start of a jump.
    if (IsKeyDown(KEY_SPACE)) {
        player->jumping = 1;
        player->velocity_y = JUMP_VELOCITY;
    }

    // Carry out physics calculations whilst jumping.
    if (player->jumping) {
        player->velocity_y -= GRAVITY * GetFrameTime(); // v = u + at
        player->pos_y += player->velocity_y * GetFrameTime(); // s = vt

        // Re-adjust if player went below floor level.
        if (player->pos_y <= FLOOR) {
            player->pos_y = FLOOR;
        }
    }

    if (player->pos_y >= CEILING) {
        kill_player(screen);
    }

    for (int i = 0; i < obstacles->length; i++) {
        // Draw obstacles.
        DrawRectangle(
            obstacles->data[i].pos_x,
            GetScreenHeight() - obstacles->data[i].pos_y,
            obstacles->data[i].width,
            obstacles->data[i].height,
            GREEN
        );

        // Update obstacle position.
        obstacles->data[i].pos_x -= obstacles->data[i].speed * GetFrameTime();

        // Remove obstacle if it went off screen.
        if (obstacles->data[i].pos_x < -obstacles->data[i].width) {
            remove_at((*obstacles), i);
        }

        // Kill user if collision with obstacle occurred (could have used
        // `CheckCollisionRecs` but we can use this instead of creating rectangles).
        if (
            obstacles->data[i].pos_x <= player->pos_x + player->sprite.width
            && obstacles->data[i].pos_x + obstacles->data[i].width >= player->pos_x
            && obstacles->data[i].pos_y <= player->pos_y + player->sprite.height
            && obstacles->data[i].pos_y + obstacles->data[i].height >= player->pos_y
        ) {
            kill_player(screen);
        }
    }

    // Spawn the text obstacle if the time has come. TODO incorporate levels, currently
    // this just uses infinite mode. Also TODO difficulty progression in infinite mode.
    if (time(NULL) > screen->game.next_spawn) {
        screen->game.next_spawn += SPAWN_TIME();
        int rand_y = RAND_HEIGHT();
        struct obstacle obs = { GetScreenWidth() - 50, rand_y, 30, 30, 150 }; // TODO maybe use a sprite instead.
        push((*obstacles), obs);
    }

    // Update and render score for current game.
    screen->game.game_score += GetFrameTime();
    char score_indicator[25] = { 0 };
    sprintf(score_indicator, "%f seconds", screen->game.game_score);
    DrawText(score_indicator, GetScreenWidth() - 250, 50, 12, BLACK);
}

// TODO this is just for infinite runner so far.
void setup_game(struct game* game) {
    srand(time(NULL)); // Set new RNG seed.
    init_vector(game->obstacles, DEFAULT_OBSTACLE_CAP, struct obstacle);
    game->game_score = 0;
    game->next_spawn = time(NULL) + SPAWN_TIME();
    game->player = (struct player) { PLAYER_X, FLOOR, false, 0, LoadTexture(PLAYER_TEXTURE) };
}

void kill_player(struct screen *screen) {
    deinit_vector(screen->game.obstacles);
    UnloadTexture(screen->game.player.sprite);
    screen->score_board.last_score = screen->game.game_score;
    screen->score_board.high_score = MAX(screen->score_board.high_score, screen->score_board.last_score);
    screen->view = DEATH_SCREEN;
}

// Rectangle pSource = { 0.0, 0.0, (float) player->sprite.width, (float) player->sprite.height };

// Rectangle pDest = {
//     player->pos_x + (player->width / 2.0),
//     player->width,
//     player->height
// };
// Vector2 pOrigin = { player->sprite.width / 2.0, player->sprite.height / 2.0 };
// DrawTexturePro(player->sprite, pSource, pDest, pOrigin, targetRotation, WHITE);
