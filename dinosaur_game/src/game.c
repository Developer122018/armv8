#include "../lib/drawers.h"
#include "../lib/vector.h"
#include "../lib/game.h"

#include "raylib.h"

#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#include "../lib/level_parser.h"

void draw_game(struct screen *screen, FILE* level) {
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
        player->jumping = true;
        player->velocity_y = JUMP_VELOCITY;
    }

    // Carry out physics calculations whilst jumping.
    if (player->jumping) {
        player->velocity_y -= GRAVITY * GetFrameTime(); // v = u + at
        player->pos_y += player->velocity_y * GetFrameTime(); // s = vt

        // Turn off jumping.
        if (player->pos_y <= FLOOR) {
            player->pos_y = FLOOR;
            player->jumping = false;
            player->velocity_y = 0;
        }
    }

    if (player->pos_y >= CEILING) {
        end_game(screen, "You Died!");
        return;
    }

    // Last obstacle parsed, and last obstacle moved off the screen
    if (screen->game.next_spawn == 0 && obstacles->length == 0) {
        end_game(screen, "Level Complete!");
        return;
    }

    for (int i = 0; i < obstacles->length; i++) {
        // Remove obstacle if it went off screen.
        if (obstacles->data[i].pos_x < -obstacles->data[i].width) {
            remove_at((*obstacles), i);
            i--;
            continue;
        }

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

        // Kill user if collision with obstacle occurred (could have used
        // `CheckCollisionRecs` but we can use this instead of creating rectangles).
        if (
            obstacles->data[i].pos_x <= player->pos_x + player->sprite.width
            && obstacles->data[i].pos_x + obstacles->data[i].width >= player->pos_x
            && obstacles->data[i].pos_y <= player->pos_y + player->sprite.height
            && obstacles->data[i].pos_y + obstacles->data[i].height >= player->pos_y
        ) {
            end_game(screen, "You Died!");
            return;
        }
    }

    // Spawn the next obstacle if the time has come.
    if (screen->game.next_spawn != 0 && time(NULL) > screen->game.next_spawn) {
        push((*obstacles), screen->game.next_obstacle);
        set_next_obstacle(&screen->game, level);
    }

    // Update and render score for current game.
    screen->game.score += GetFrameTime();
    char score_indicator[25] = { 0 };
    sprintf(score_indicator, "%f seconds", screen->game.score);
    DrawText(score_indicator, GetScreenWidth() - 250, 50, 12, BLACK);
}

void set_next_obstacle(struct game* game, FILE* level) {
    // TODO difficulty progression in infinite mode
    // Infinite mode - set to random obstacle
    if (level == NULL) {
        game->next_spawn += SPAWN_TIME();
        // TODO use a sprite for obstacle?
        struct obstacle obs = { OBSTACLE_INITIAL_X, RAND_HEIGHT(), 30, 30, 150 };
        game->next_obstacle = obs;
    } else {
        // Parse from file
        parse_obstacle(game, level);
    }
}

void setup_game(struct game* game, FILE* level) {
    srand(time(NULL)); // Set new RNG seed.
    init_vector(game->obstacles, DEFAULT_OBSTACLE_CAP, struct obstacle);
    game->score = 0;
    game->next_spawn = time(NULL);
    set_next_obstacle(game, level);
    game->player = (struct player) { PLAYER_X, FLOOR, false, 0, LoadTexture(PLAYER_TEXTURE) };
}

// TODO: display message on death screen
void end_game(struct screen *screen, char* msg) {
    deinit_vector(screen->game.obstacles);
    UnloadTexture(screen->game.player.sprite);
    screen->score_board.last_score = screen->game.score;
    screen->score_board.high_score = MAX(screen->score_board.high_score, screen->score_board.last_score);
    screen->view = DEATH_SCREEN;
}
