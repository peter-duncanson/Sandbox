#pragma once
#include <raylib.h>

typedef struct {
    Rectangle rect;
    Vector2 pos;
    Vector2 azimuth;
    float hold_timer;
    bool will_move;
    bool will_dash;
} Player;

Player player_init(Vector2 start_pos, Rectangle sprite_rect);
void player_poll_input(Player *player, float dt);
void player_move(Player *player);
void player_draw(const Player *player, Texture2D tileset);
