#include "player.h"
#include "game.h" // <- for TILE_SIZE and HOLD_DELAY

Player player_create(Vector2 start_pos, Rectangle sprite_rect)
{
    return (Player) {
        .rect = sprite_rect,
        .pos = start_pos,
        .azimuth = (Vector2) { 0.0f, 0.0f },
        .will_move = false,
        .will_dash = false,
        .hold_timer = 0.0f,
    };
}

void player_poll_input(Player *player, float dt)
{
    if (IsKeyPressed(KEY_SPACE)) {
        player->will_dash = true;
    }

    bool holding = IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D);

    if (holding) {
        player->hold_timer += dt;
    } else {
        player->hold_timer = 0.0f;
    }

    if (player->will_move) {
        return;
    }

    if (IsKeyPressed(KEY_W)) {
        player->azimuth.y = -1;
        player->will_move = true;
        player->hold_timer = 0.0f;
    }

    else if (IsKeyPressed(KEY_A)) {
        player->azimuth.x = -1;
        player->will_move = true;
        player->hold_timer = 0.0f;
    }

    else if (IsKeyPressed(KEY_S)) {
        player->azimuth.y = 1;
        player->will_move = true;
        player->hold_timer = 0.0f;
    }

    else if (IsKeyPressed(KEY_D)) {
        player->azimuth.x = 1;
        player->will_move = true;
        player->hold_timer = 0.0f;
    }

    if (player->hold_timer >= HOLD_DELAY) {
        player->hold_timer = 0;
        if (IsKeyDown(KEY_W)) {
            player->azimuth.y = -1;
            player->will_move = true;
        }

        if (IsKeyDown(KEY_A)) {
            player->azimuth.x = -1;
            player->will_move = true;
        }

        if (IsKeyDown(KEY_S)) {
            player->azimuth.y = 1;
            player->will_move = true;
        }

        if (IsKeyDown(KEY_D)) {
            player->azimuth.x = 1;
            player->will_move = true;
        }
    }
}
