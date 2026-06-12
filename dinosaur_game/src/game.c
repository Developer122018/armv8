#include "../lib/drawers.h"
#include "../lib/vector.h"
#include "../lib/game.h"

#include "raylib.h"
#include "raymath.h"

#include <stdio.h>
#include <time.h>
#include <math.h>

typedef struct {
    Vector2 vertices[4];
} rect;

rect get_rotated_rect(float cx, float cy, float width, float height, float angle_degrees) {
    rect rect;
    float angle_rad = angle_degrees * DEG2RAD;
    float cos_a = cosf(angle_rad);
    float sin_a = sinf(angle_rad);

    float half_w = width / 2.0f;
    float half_h = height / 2.0f;

    Vector2 local_verts[4] = {
        { -half_w, -half_h },
        {  half_w, -half_h },
        {  half_w,  half_h },
        { -half_w,  half_h }
    };

    for (int i = 0; i < 4; i++) {
        rect.vertices[i].x = cx + (local_verts[i].x * cos_a - local_verts[i].y * sin_a);
        rect.vertices[i].y = cy + (local_verts[i].x * sin_a + local_verts[i].y * cos_a);
    }

    return rect;
}

bool check_sat_collision(rect box1, rect box2) {
    Vector2 axes[4];

    // Box 1 Normals
    axes[0] = (Vector2){ -(box1.vertices[1].y - box1.vertices[0].y), box1.vertices[1].x - box1.vertices[0].x };
    axes[1] = (Vector2){ -(box1.vertices[3].y - box1.vertices[0].y), box1.vertices[3].x - box1.vertices[0].x };
    // Box 2 Normals
    axes[2] = (Vector2){ -(box2.vertices[1].y - box2.vertices[0].y), box2.vertices[1].x - box2.vertices[0].x };
    axes[3] = (Vector2){ -(box2.vertices[3].y - box2.vertices[0].y), box2.vertices[3].x - box2.vertices[0].x };

    for (int a = 0; a < 4; a++) {
        Vector2 axis = Vector2Normalize(axes[a]);

        // Project Box 1
        float min1 = Vector2DotProduct(box1.vertices[0], axis);
        float max1 = min1;
        for (int i = 1; i < 4; i++) {
            float p = Vector2DotProduct(box1.vertices[i], axis);
            if (p < min1) min1 = p;
            if (p > max1) max1 = p;
        }

        // Project Box 2
        float min2 = Vector2DotProduct(box2.vertices[0], axis);
        float max2 = min2;
        for (int i = 1; i < 4; i++) {
            float p = Vector2DotProduct(box2.vertices[i], axis);
            if (p < min2) min2 = p;
            if (p > max2) max2 = p;
        }

        if (max1 < min2 || max2 < min1) {
            return false; 
        }
    }

    return true; 
}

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

    //Carry out physics calculations whilst jumping.
    if(IsKeyDown(KEY_SPACE)){
        player->velocity_y = MIN(player->velocity_y + GRAVITY  * GetFrameTime(), TERMINAL_VELOCITY); // v = u + at
    }
    else{
        player->velocity_y = MAX(player->velocity_y - GRAVITY  * GetFrameTime(), -TERMINAL_VELOCITY); // v = u + at
    }
    player->pos_y += player->velocity_y * GetFrameTime(); // s = vt

    if (player->pos_y >= CEILING || player->pos_y <= FLOOR) {
        kill_player(screen);
    }

    
    float playerRotation = MAX(MIN(player->velocity_y * -0.25, 45.0), -45.0);
    float playerCenterX = player->pos_x + (player->sprite.width / 2.0);
    float playerCenterY = player->pos_y - (player->sprite.height / 2.0); 

    rect playerHitbox = get_rotated_rect(
        playerCenterX, 
        playerCenterY, 
        player->sprite.width, 
        player->sprite.height, 
        playerRotation * -1.0
    );

    // DRAW PLAYER DEBUG HITBOX (Red Outline)
    for (int i = 0; i < 4; i++) {
        Vector2 p1 = { playerHitbox.vertices[i].x, GetScreenHeight() - playerHitbox.vertices[i].y };
        Vector2 p2 = { playerHitbox.vertices[(i + 1) % 4].x, GetScreenHeight() - playerHitbox.vertices[(i + 1) % 4].y };
        DrawLineV(p1, p2, RED);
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

        float obsCenterX = obstacles->data[i].pos_x + (obstacles->data[i].width / 2.0);
        float obsCenterY = obstacles->data[i].pos_y - (obstacles->data[i].height / 2.0);
        rect obstacleHitbox = get_rotated_rect(obsCenterX, obsCenterY, obstacles->data[i].width, obstacles->data[i].height, 0.0);

        // Kill user if collision with obstacle occurred (could have used
        // `CheckCollisionRecs` but we can use this instead of creating rectangles).
        if (check_sat_collision(playerHitbox, obstacleHitbox)) {
            kill_player(screen);
        }
    }

    // Spawn the text obstacle if the time has come.
    // TODO incorporate levels, currently this just uses infinite mode.
    // TODO difficulty progression in infinite mode.
    double elapsed_time = difftime(time(NULL), screen->game.start_time);
    if (time(NULL) > screen->game.next_spawn) {
        double current_spawn_interval = BASE_SPAWN_TIME - (elapsed_time * SPAWN_SCALING);
        if (current_spawn_interval < MIN_SPAWN_TIME) {
            current_spawn_interval = MIN_SPAWN_TIME;
        }
        screen->game.next_spawn = time(NULL) + current_spawn_interval;

        int current_speed = BASE_SPEED + (elapsed_time * SPEED_SCALING);

        int spawn_count = 1;
        if (elapsed_time >= TRIPLE_SPAWN_TIME) {
            spawn_count = 3;
        } else if (elapsed_time >= DOUBLE_SPAWN_TIME) {
            spawn_count = 2;
        }

        //screen->game.next_spawn += SPAWN_TIME();
        for (int i = 0; i < spawn_count; i++) {
            int rand_y = RAND_HEIGHT();
            struct obstacle obs = { GetScreenWidth() - 50, rand_y, 30, 30, current_speed }; // TODO maybe use a sprite instead.
            push((*obstacles), obs);
        }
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
    game->player = (struct player) { PLAYER_X, GetScreenHeight() / 2, 0, LoadTexture(PLAYER_TEXTURE) };
}

void kill_player(struct screen *screen) {
    deinit_vector(screen->game.obstacles);
    UnloadTexture(screen->game.player.sprite);
    screen->score_board.last_score = screen->game.game_score;
    screen->score_board.high_score = MAX(screen->score_board.high_score, screen->score_board.last_score);
    screen->view = DEATH_SCREEN;
}
