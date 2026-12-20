#include "game.h"

// const int level[] = {
//     0, 0, 0, 0, 0, 0, 0, 0,
//     0, 0, 0, 0, 0, 0, 1, 0,
//     0, 0, 0, 1, 0, 0, 0, 0,
//     0, 1, 0, 1, 1, 0, 0, 0,
//     1, 1, 1, 1, 1, 1, 1, 1,
// };

typedef enum {
    EAST = 1,
    WEST = -1
} SpriteDirection;

typedef struct {
    Texture2D texture;
    Rectangle dest_rect;
    Vector2 vel;
    SpriteDirection dir;
} Sprite;

void move_player(Sprite *player)
{
    player->vel.x = 0.0;
    if (IsKeyDown(KEY_D)) {
        player->vel.x = 100.0;
        player->dir = WEST;
        // player->dest_rect.x += 100.0 * GetFrameTime();
    }

    if (IsKeyDown(KEY_A)) {
        player->vel.x = -100.0;
        player->dir = EAST;
       player->dest_rect.x -= 100.0 * GetFrameTime();
    }

    if (IsKeyPressed(KEY_SPACE)) {
        player->vel.y = -2000.0;
    }
}

void apply_gravity(Sprite *sprite)
{
    sprite->vel.y += 10.0;
    if (sprite->vel.y > 100) {
        sprite->vel.y = 100;
    }
}

void apply_vel(Sprite *sprite)
{
    sprite->dest_rect.x += sprite->vel.x * GetFrameTime();
    sprite->dest_rect.y += sprite->vel.y * GetFrameTime();

}

int main(void)
{

    // init app (global raylib context)
    InitWindow(600, 400, "AWESOME!");
    // SetTargetFPS(60);

    Texture2D sphere = LoadTexture("assets/tree.png");
    Texture2D rock = LoadTexture("assets/rock1.png");

    Sprite player = (Sprite) {
        .texture = sphere,
        .dir = WEST,
        .dest_rect = (Rectangle) {
            .x = 10.0,
            .y = 10.0,
            .width = 64.0,
            .height = 128.0,
        }
    };

    Sprite danger = (Sprite) {
        .texture = rock,
        .dir = WEST,
        .dest_rect = (Rectangle) {
            .x = 10.0,
            .y = 10.0,
            .width = 64.0,
            .height = 64.0,
        }
    };

    // run app
    while (!WindowShouldClose()) {
        // update section
        move_player(&player);
        apply_gravity(&player);
        apply_vel(&player);


        if (player.dest_rect.y > GetScreenHeight() - player.dest_rect.height) {
            player.dest_rect.y = GetScreenHeight() - player.dest_rect.height;
        }
        if (danger.dest_rect.y > GetScreenHeight() - player.dest_rect.height) {
            danger.dest_rect.y = GetScreenHeight();
        }

        BeginDrawing();
        // all drawing happens here

        ClearBackground(SKYBLUE);
        // DrawTexture(sphere, 10.0, 100.0, RAYWHITE);
            
        DrawTexturePro(
                player.texture,
                (Rectangle){ 0, 0, 64 * player.dir, 128 },
                player.dest_rect,
                (Vector2){0, 0},
                0.0,
                RAYWHITE
        );

        DrawTexturePro(
                danger.texture,
                (Rectangle){ 0, 0, 64 * danger.dir, 64 },
                danger.dest_rect,
                (Vector2){0, 0},
                0.0,
                RAYWHITE
        );

        EndDrawing();
    }
    
    UnloadTexture(sphere);


    CloseWindow();

    return 0;
}
