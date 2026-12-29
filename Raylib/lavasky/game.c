#include "game.h"


void move_player(Sprite *player)
{
    if (IsKeyDown(KEY_D)) {
        player->vel.x = 100;
        player->dir = WEST;
    }

    if (IsKeyDown(KEY_A)) 
}
