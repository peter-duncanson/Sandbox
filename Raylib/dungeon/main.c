#include <stdlib.h>
#include <time.h>
#include <raylib.h>

const int width = 800;
const int height = 600;
const int tile_size = 32;
const int cols = 23;
const int rows = 15;

const float tick_rate = 0.15f;
const float hold_delay = 0.15f;

typedef struct {
    Rectangle dest_rect;
    Vector2 pos;
} Sprite;

typedef struct {
    Rectangle rect;
    Vector2 pos;
    Vector2 azimuth;
    float hold_timer;
    bool will_move;
    bool will_dash;
} Player;

static inline void draw_tiles(Vector2 pos, Texture2D tileset, Rectangle source_rect)
{
    pos.y = 0;
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 25; j++) {
            DrawTextureRec(tileset, source_rect, pos, WHITE);
            pos.x += 32;
        }
        pos.y += 32;
        pos.x = 0;
    }
}

static inline void poll_player_movement(Player *player, float dt)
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

    if (player->hold_timer >= hold_delay) {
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

static inline void move_player(Player *player)
{
    int move_distance = (player->will_move * tile_size) + (player->will_dash * tile_size * 3);
    player->pos.x += player->azimuth.x * move_distance;
    player->pos.y += player->azimuth.y * move_distance;
    player->azimuth.x = 0;
    player->azimuth.y = 0;
    player->will_move = false;
    player->will_dash = false;
}


static inline void draw_player(Player *player, Texture2D tileset)
{
    DrawTextureRec(tileset, player->rect, player->pos, WHITE);
}

int main(void)
{
    srand(time(NULL));

    InitWindow(width, height, "tiletest");
    SetTargetFPS(60);


    float tick_timer = 0.0f;

    Rectangle tiles[24][24];
    Texture2D tileset = LoadTexture("assets/floor.png");
    for (int i = 0; i < 24; i++) {
        for (int j = 0; j < 24; j++) {
            tiles[i][j] = (Rectangle) {
                (float)(j * tile_size),
                (float)(i * tile_size),
                (float)tile_size,
                (float)tile_size,
            };
        }
    }
    Rectangle dirt0 = tiles[22][0];
    Rectangle dirt1 = tiles[22][1];
    Rectangle dirt2 = tiles[23][0];
    Rectangle dirt3 = tiles[23][1];
    Rectangle wall = tiles[21][1];
    Vector2 pos = { 0.0f, 0.0f };


    Player player = {
        .rect = tiles[21][0],
        .pos = (Vector2) { 1.0f, 1.0f },
        .azimuth = (Vector2) { 0.0f, 0.0f },
        .will_move = false,
        .will_dash = false,
    };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        tick_timer += dt;
        
        poll_player_movement(&player, dt);


        if (tick_timer >= tick_rate) {
            if (player.will_move) {
                move_player(&player);
            }
            tick_timer -= tick_rate;
        }

        BeginDrawing();

        ClearBackground(BLACK);
        draw_tiles(pos, tileset, dirt0);

        draw_player(&player, tileset);
        EndDrawing();
    }

    UnloadTexture(tileset);
    CloseWindow();

    return 0;
}
