#include "../lib/drawers.h"
#include "../lib/vector.h"
#include "../lib/game.h"
#include "../lib/level_parser.h"
#include "../lib/app_types.h"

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

void draw_scrolling_background( struct background* bg) {
    Texture2D background = bg->bg_layer1;
    SetTextureFilter(background, TEXTURE_FILTER_BILINEAR);

    static float scrolling = 0.0; //only allocates memory once so you dont reset
    float scrollSpeed = 20.0;

    scrolling -= scrollSpeed * GetFrameTime();
    //reset to 0
    if (scrolling <= -VIRTUAL_W) {
        scrolling = 0.0;
    }

    ClearBackground(COLOUR_BG);
    Rectangle src = { 0.0, 0.0, background.width, background.height };
    Rectangle dest1 = { scrolling, 0, VIRTUAL_W, VIRTUAL_H };
    DrawTexturePro(background, src, dest1, (Vector2){ 0, 0 }, 0.0f, Fade(WHITE, 0.25f));

    Rectangle dest2 = { (VIRTUAL_W + scrolling), 0, VIRTUAL_W, VIRTUAL_H };
    DrawTexturePro(background, src, dest2, (Vector2){ 0, 0 }, 0.0f, Fade(WHITE, 0.25f));
}

void draw_game(struct screen *screen, FILE* level, struct background* bg) {
    // C doesn't know the pointers are compatible since vector() produces
    // an anonymous struct, so it'll complain (but we know they are the same).
    obstacle_vec* obstacles = &screen->game.obstacles;
    obstacle_vec* modifiers = &screen->game.modifiers;
    struct player* player = &screen->game.player;

    //draw scrolling background before everyhting else
    draw_scrolling_background(bg);

    
   if (IsKeyDown(KEY_SPACE)) {
        player->frame_timer += GetFrameTime();
        
        // Lower this value to flap faster, raise it to flap slower
        if (player->frame_timer >= 0.1f) { 
            player->frame_timer = 0.0f;
            player->current_frame = (player->current_frame + 1) % 3;
        }
    } else {
        // Falling or stationary: default to the middle frame
        player->current_frame = 1; 
        player->frame_timer = 0.0f;
    }

    // Reference the currently chosen texture shortcut
    Texture2D current_sprite = player->sprites[player->current_frame];

    float target_width = PLAYER_WIDTH;  
    float target_height = PLAYER_HEIGHT; 

    Rectangle source_rec = { 0.0f, 0.0f, (float)current_sprite.width, (float)current_sprite.height };

    Rectangle dest_rec = {
        player->pos_x, 
        VIRTUAL_H - player->pos_y, 
        target_width, 
        target_height
    };

    Vector2 origin = { target_width / 2.0f, target_height / 2.0f };

    float playerRotation = MAX(MIN(player->velocity_y * -0.25, 45), -45);

    DrawTexturePro(
        current_sprite,
        source_rec,
        dest_rec,
        origin,
        playerRotation,
        //COLOUR_PLAYER
        WHITE
    );

    // Carry out physics calculations whilst jumping.
    if (IsKeyDown(KEY_SPACE)) {
        player->velocity_y = MIN(player->velocity_y + GRAVITY  * GetFrameTime(), TERMINAL_VELOCITY); // v = u + at
    } else {
        player->velocity_y = MIN(player->velocity_y - GRAVITY  * GetFrameTime(), TERMINAL_VELOCITY); // v = u + at
    }
    player->pos_y += player->velocity_y * GetFrameTime(); // s = vt

    int spikeWidth = 20;  
    int spikeHeight = 25;
    int screenWidth = GetScreenWidth();

    // ceiling spikes
    for (int x = 0; x < screenWidth; x += spikeWidth) {
        Vector2 v1 = { x, (CEILING - spikeHeight) };                 // top left base
        Vector2 v2 = { (x + spikeWidth),  (CEILING - spikeHeight) };  // top right base
        Vector2 v3 = { (x + (spikeWidth / 2.0)),  CEILING };          // the tip (pointing down)
        
        DrawTriangle(v1, v3, v2, COLOUR_OBSTACLE);
    }

    // floor spikes
    for (int x = 0; x < screenWidth; x += spikeWidth) {
        Vector2 v1 = { x, (FLOOR + spikeHeight) };                   // bottom left base
        Vector2 v2 = { (x + (spikeWidth / 2.0)),  FLOOR };            // the tip (pointing up)
        Vector2 v3 = { (x + spikeWidth),  (FLOOR + spikeHeight) };    // bottom right base
        
        DrawTriangle(v1, v3, v2, COLOUR_OBSTACLE); 
    }

    float spikeTolerance = 8.0; 

    float deadlyCeiling = CEILING + spikeHeight + (target_height / 2.0) - spikeTolerance;
    float deadlyFloor   = FLOOR - spikeHeight - (target_height / 2.0) + spikeTolerance;

    if (player->pos_y <= deadlyCeiling || player->pos_y >= deadlyFloor) {
        end_game(screen, level);
        return;
    }

    //float playerRotation = MAX(MIN(player->velocity_y * -0.25, 45.0), -45.0);
    // float playerCenterX = player->pos_x + (target_width / 2.0);
    // float playerCenterY = player->pos_y - (target_height / 2.0); 

    float playerCenterX = player->pos_x;
    float playerCenterY = player->pos_y;

    rect playerHitbox = get_rotated_rect(
         playerCenterX,
         playerCenterY,
         target_width,
         target_height,
         playerRotation * -1.0
     );

    //DRAW PLAYER DEBUG HITBOX (Red Outline)
    // for (int i = 0; i < 4; i++) {
    //     Vector2 p1 = { playerHitbox.vertices[i].x, VIRTUAL_H - playerHitbox.vertices[i].y };
    //     Vector2 p2 = { playerHitbox.vertices[(i + 1) % 4].x, VIRTUAL_H - playerHitbox.vertices[(i + 1) % 4].y };
    //     DrawLineV(p1, p2, RED);
    // }

    // Last obstacle parsed, and last obstacle moved off the screen
    if (level != NULL) {
        if (screen->game.next_spawn == 0 && obstacles->length == 0) {
            win_game(screen, level);
            return;
        }
    }

    for (int i = 0; i < obstacles->length; i++) {
        // Remove obstacle if it went off screen.
        if (obstacles->data[i].pos_x < -obstacles->data[i].width) {
            remove_at((*obstacles), i);
            i--;
            continue;
        }

        //make a trail for the obstacle
        for (int t = 1; t <= 5; t++) {
            //put the trail slightly behind the box but travelling at same speed
            float trail = obstacles->data[i].pos_x + (obstacles->data[i].speed * 0.02f * t);
            DrawRectangle(
                trail,
                VIRTUAL_H - obstacles->data[i].pos_y + (t * 2),
                obstacles->data[i].width,
                obstacles->data[i].height - (t * 4),
                ColorAlpha(COLOUR_OBSTACLE, 0.4f /t) //fade it out
            );
        }

        // Draw obstacles.
        DrawRectangle(
            obstacles->data[i].pos_x,
            VIRTUAL_H - obstacles->data[i].pos_y,
            obstacles->data[i].width,
            obstacles->data[i].height,
            COLOUR_OBSTACLE
        );
        // Update obstacle position.
        obstacles->data[i].pos_x -= obstacles->data[i].speed * GetFrameTime();

        float obsCenterX = obstacles->data[i].pos_x + (obstacles->data[i].width / 2.0);
        float obsCenterY = obstacles->data[i].pos_y - (obstacles->data[i].height / 2.0);
        rect obstacleHitbox = get_rotated_rect(obsCenterX, obsCenterY, obstacles->data[i].width, obstacles->data[i].height, 0.0);

        // Kill user if collision with obstacle occurred (could have used
        // `CheckCollisionRecs` but we can use this instead of creating rectangles).
        if (check_sat_collision(playerHitbox, obstacleHitbox)) {
            // Check if the user has extra lives 
            if(screen->game.extra_lives >0){
                screen->game.extra_lives--;
                remove_at((*obstacles), i);
                i--;    
                continue;
            }
            else{
                end_game(screen, level);
                return;
            }
        }
    }

    for (int i = 0; i < modifiers->length; i++) {
        // Remove modifier if it went off screen.
        if (modifiers->data[i].pos_x < -modifiers->data[i].width) {
            remove_at((*modifiers), i);
            i--;
            continue;
        }

        // Draw modifier.
        DrawRectangle(
            modifiers->data[i].pos_x,
            VIRTUAL_H - modifiers->data[i].pos_y,
            modifiers->data[i].width,
            modifiers->data[i].height,
            COLOUR_MODIFIER
        );
        // Update modifier position.
        modifiers->data[i].pos_x -= modifiers->data[i].speed * GetFrameTime();

        float obsCenterX = modifiers->data[i].pos_x + (modifiers->data[i].width / 2.0);
        float obsCenterY = modifiers->data[i].pos_y - (modifiers->data[i].height / 2.0);
        rect modifierHitbox = get_rotated_rect(obsCenterX, obsCenterY, modifiers->data[i].width, modifiers->data[i].height, 0.0);

        // If we hit a modifier add an extra life and remove modifier
        if (check_sat_collision(playerHitbox, modifierHitbox)) {
            screen->game.extra_lives += 1;
            remove_at((*modifiers), i);
            i--; 
            continue;
        }
    }

    // Check if we should spawn a modifier 
    if (time(NULL) > screen->game.next_modifier_spawn) {
        
        int random_value = (rand() % 10) + 1;
        if (random_value % 2 == 0) {
            double elapsed_time = difftime(time(NULL), screen->game.start_time);
            int current_speed = BASE_SPEED + (elapsed_time * SPEED_SCALING);
            struct obstacle obs = { OBSTACLE_INITIAL_X, RAND_HEIGHT(), MODIFIER_SIZE, MODIFIER_SIZE, current_speed };
            push((*modifiers), obs);
        }
        screen->game.next_modifier_spawn = time(NULL) + 5 + (rand() % 6);
    }
    // Spawn the next obstacle(s) if the time has come.
    if (screen->game.next_spawn != 0 && time(NULL) > screen->game.next_spawn) {
        for (int i = 0; i < screen->game.next_obstacle_count; i++) {
            push((*obstacles), screen->game.next_obstacle[i]);
        }
        set_next_obstacle(&screen->game, level);
    }

    // Flashing warning indicator 
    if (screen->game.next_spawn != 0) {
        if (fmod(GetTime(), 0.5) < 0.25) {
            for (int i = 0; i < screen->game.next_obstacle_count; i++) {
                
                float warning_y = VIRTUAL_H - screen->game.next_obstacle[i].pos_y;
                float warning_x = VIRTUAL_W - 25.0f; 
                DrawCircle(warning_x, warning_y, 8.0f, ColorAlpha(COLOUR_LOSE_ACCENT, 0.7f));
                
                // This draw a horzontal line, but it might be too much ?
                DrawLine(0, warning_y, warning_x, warning_y, ColorAlpha(COLOUR_LOSE_ACCENT, 0.3f));
            }
        }
    }

    // Draw the number of lives the player has
    char lives_left[25] = {0};
    sprintf(lives_left, "Lives: %d", screen->game.extra_lives + 1);
    //improves readability by putting a bg-coloured shadow
    DrawTextEx(screen->font, lives_left, (Vector2){VIRTUAL_W - 250+2, 80+2}, FONT_SIZE, 2.0f, COLOUR_BG);
    DrawTextEx(screen->font, lives_left, (Vector2){VIRTUAL_W - 250, 80}, FONT_SIZE,2.0f, COLOUR_TEXT);

    // Update and render score for current game.
    screen->game.score += GetFrameTime();
    char score_indicator[25] = { 0 };
    sprintf(score_indicator, "%.2f seconds", screen->game.score);
    //improves readability by putting a bg-coloured shadow
    DrawTextEx(screen->font,score_indicator, (Vector2){VIRTUAL_W - 250+2, 50+2}, FONT_SIZE, 2.0f, COLOUR_BG);
    DrawTextEx(screen->font,score_indicator, (Vector2){VIRTUAL_W - 250, 50}, FONT_SIZE, 2.0f,COLOUR_TEXT);
}

void set_next_obstacle(struct game* game, FILE* level) {
    game->next_obstacle_count = 1;
    int p_height = PLAYER_HEIGHT;

    // Infinite mode - set to random obstacle
    if (level == NULL) {
        double elapsed_time = difftime(time(NULL), game->start_time);

        double current_spawn_interval = BASE_SPAWN_TIME - (elapsed_time * SPAWN_SCALING);
        if (current_spawn_interval < MIN_SPAWN_TIME) {
            current_spawn_interval = MIN_SPAWN_TIME;
        }
        game->next_spawn = time(NULL) + current_spawn_interval;

        int current_speed = BASE_SPEED + (elapsed_time * SPEED_SCALING);

        if (elapsed_time >= TRIPLE_SPAWN_TIME) {
            game->next_obstacle_count = 3;
        } else if (elapsed_time >= DOUBLE_SPAWN_TIME) {
            game->next_obstacle_count = 2;
        }

        int current_size = BASE_OBSTACLE_SIZE + (elapsed_time * OBSTACLE_SIZE_SCALING);
        if(current_size > MAX_OBSTACLE_SIZE){
            current_size = MAX_OBSTACLE_SIZE;
        }

        int *heights = malloc(3 * sizeof(int));
        if (heights == NULL) {
            return; 
        }

        heights[0] = RAND_HEIGHT();

        for (int i = 1; i < game->next_obstacle_count; i++) {
            bool is_unique = false;
            int temp_height;

            while (!is_unique) {
                temp_height = RAND_HEIGHT();
                is_unique = true; 
                for (int j = 0; j < i; j++) {
                    if (temp_height >= heights[j] -p_height && temp_height <= heights[j] + p_height) {
                        is_unique = false; 
                        break;           
                    }
                }
            }
            heights[i] = temp_height;
        }

        for (int i = 0; i < game->next_obstacle_count; i++) {
            struct obstacle obs = { OBSTACLE_INITIAL_X, heights[i], current_size, current_size, current_speed };
            game->next_obstacle[i]= obs;
        }
        free(heights);
    } else {
        // Parse from file
        parse_obstacle(game, level);
    }
}

void setup_game(struct game* game, FILE* level) {
    srand(time(NULL)); // Set new RNG seed.
    init_vector(game->obstacles, DEFAULT_OBSTACLE_CAP, struct obstacle);
    init_vector(game->modifiers, DEFAULT_OBSTACLE_CAP, struct obstacle);
    game->start_time = time(NULL); // Set start time to current time
    game->score = 0;
    game->extra_lives = 0;
    game->next_spawn = time(NULL);
    set_next_obstacle(game, level);
    game->player = (struct player) { 
        .pos_x = PLAYER_X, 
        .pos_y = (float)VIRTUAL_H / 2.0f, 
        .velocity_y = 0, 
        .sprites = {
            LOAD_TEXTURE("dragon_up.png"),   
            LOAD_TEXTURE("dragon_mid.png"),  
            LOAD_TEXTURE("dragon_down.png") 
        },
        .current_frame = 1, // Start on the middle frame
        .frame_timer = 0.0f
    };
}

void end_game(struct screen *screen, FILE* level) {
    deinit_vector(screen->game.obstacles);
    deinit_vector(screen->game.modifiers);
    UnloadTexture(screen->game.player.sprites[0]);
    UnloadTexture(screen->game.player.sprites[1]);
    UnloadTexture(screen->game.player.sprites[2]);
    screen->game.extra_lives = 0;

    //close level file if not infinite mode
    if (level!=NULL) {
        fclose(level);
    }
    screen->score_board.last_score = screen->game.score;
    screen->score_board.high_score = MAX(screen->score_board.high_score, screen->score_board.last_score);
    screen->view = DEATH_SCREEN;
}

void win_game(struct screen *screen, FILE* level) {
    deinit_vector(screen->game.obstacles);
    UnloadTexture(screen->game.player.sprites[0]);
    UnloadTexture(screen->game.player.sprites[1]);
    UnloadTexture(screen->game.player.sprites[2]);

    //close level file if not infinite mode
    if (level!=NULL) {
        fclose(level);
    }
    screen->score_board.last_score = screen->game.score;
    screen->score_board.high_score = MAX(screen->score_board.high_score, screen->score_board.last_score);
    screen->view = WIN_SCREEN;
}