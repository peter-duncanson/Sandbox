#include <stdlib.h>
#include <time.h>
#include <raylib.h>
#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TILE_SIZE 32
#define COLS 25
#define ROWS 15
#define TILESET_SIZE 6


const float tick_rate = 0.2f;
const float hold_delay = 0.15f;

typedef struct {
    Rectangle rect;
    Vector2 pos;
    Vector2 azimuth;
    float input_hold_timer;
    bool will_move;
    bool will_dash;
} Player;

typedef struct {
    Rectangle rect;
    Vector2 pos;
    Vector2 azimuth;
} Projectile;

// Player player_create(Texture2D tileset, Vector2 start, int idx_x, int idx_y)
// {
//     return (Player) {
//         .rect = 
//     };
// }

static inline void wall_collide(Projectile *p)
{

}

static inline void player_poll_input(Player *player, float dt)
{
    if (IsKeyPressed(KEY_SPACE)) {
        player->will_dash = true;
    }

    bool holding = IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D);

    if (holding) {
        player->input_hold_timer += dt;
    } else {
        player->input_hold_timer = 0.0f;
    }

    if (player->will_move) {
        return;
    }

    if (IsKeyPressed(KEY_W)) {
        player->azimuth.y = -1;
        player->will_move = true;
        player->input_hold_timer = 0.0f;
    }

    else if (IsKeyPressed(KEY_A)) {
        player->azimuth.x = -1;
        player->will_move = true;
        player->input_hold_timer = 0.0f;
    }

    else if (IsKeyPressed(KEY_S)) {
        player->azimuth.y = 1;
        player->will_move = true;
        player->input_hold_timer = 0.0f;
    }

    else if (IsKeyPressed(KEY_D)) {
        player->azimuth.x = 1;
        player->will_move = true;
        player->input_hold_timer = 0.0f;
    }

    if (player->input_hold_timer >= hold_delay) {
        player->input_hold_timer = 0;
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
    int move_distance = (player->will_move * TILE_SIZE) + (player->will_dash * TILE_SIZE * 3);
    player->pos.x += player->azimuth.x * move_distance;
    player->pos.y += player->azimuth.y * move_distance;
    player->azimuth.x = 0;
    player->azimuth.y = 0;
    player->will_move = false;
    player->will_dash = false;
}

// static inline draw_tiles()
// {
//
// }


int main(void)
{
    srand(time(NULL));

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "tiletest");
    SetTargetFPS(60);

    Rectangle tiles[TILESET_SIZE][TILESET_SIZE];

    Texture2D tileset = LoadTexture("../assets/floor.png");
    Texture2D corridor = LoadTexture("../assets/corridor2.png");

    SetTextureFilter(tileset, TEXTURE_FILTER_POINT);

    for (int i = 0; i < TILESET_SIZE; i++) {
        for (int j = 0; j < TILESET_SIZE; j++) {
            tiles[i][j] = (Rectangle) {
                (float)(j * TILE_SIZE),
                (float)(i * TILE_SIZE),
                (float)TILE_SIZE,
                (float)TILE_SIZE,
            };
        }
    }

    Vector2 floor_tile_pos = { 0, 0 };

    Player player = {
        .rect = (Rectangle)tiles[0][0],
        .pos = (Vector2) { 128.0f, 128.0f },
        .azimuth = (Vector2) { 0.0f, 0.0f },
        .input_hold_timer = 0.0f,
        .will_move = false,
        .will_dash = false,
    };

    Camera2D camera = { 0 };
    camera.target = player.pos;
    camera.offset = (Vector2) { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 3.0f;

    Vector2 smooth_pos = {
        player.pos.x + TILE_SIZE / 2.0f,
        player.pos.y + TILE_SIZE / 2.0f
    };

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        player_poll_input(&player, dt);

        move_player(&player);

        camera.target = (Vector2) { player.pos.x + TILE_SIZE / 2.0f, player.pos.y + TILE_SIZE / 2.0f };

        // Vector2 target_pos = { player.pos.x + TILE_SIZE / 2.0f, player.pos.y + TILE_SIZE / 2.0f };
        // camera.target.x += (target_pos.x - camera.target.x) * 15.0f * dt;
        // camera.target.y += (target_pos.y - camera.target.y) * 15.0f * dt;
        //
        // smooth_pos.x += (target_pos.x - smooth_pos.x) * 10.0f * dt;
        // smooth_pos.y += (target_pos.y - smooth_pos.y) * 10.0f * dt;
        //
        // // Round the rendered camera target to avoid sub-pixel blur
        // camera.target.x = roundf(smooth_pos.x);
        // camera.target.y = roundf(smooth_pos.y);

        BeginDrawing();

        ClearBackground(BLACK);

        BeginMode2D(camera);

        // floor_tile_pos.y = 0;
        // for (int i = 0; i < ROWS; i++) {
        //     for (int j = 0; j < COLS; j++) {
        //         if (floor_tile_pos.x != 0 &&
        //             floor_tile_pos.x != (TILE_SIZE * (COLS - 1)) &&
        //             floor_tile_pos.y != 0 &&
        //             floor_tile_pos.y != (TILE_SIZE * (ROWS - 1))) {
        //             DrawTextureRec(tileset, tiles[4][0], floor_tile_pos, WHITE);
        //         } else {
        //             DrawTextureRec(tileset, tiles[5][0], floor_tile_pos, WHITE);
        //         }
        //         floor_tile_pos.x += TILE_SIZE;
        //     }
        //     floor_tile_pos.y += TILE_SIZE;
        //     floor_tile_pos.x = 0;
        //
        // }
        DrawTexture(corridor, 16, 0, WHITE);
        DrawTextureRec(tileset, player.rect, player.pos, WHITE);
        // DrawRectangleV(player_pos, (Vector2){32, 32}, BLUE);
        EndMode2D();

        // anything drawn here is pinned to screen
        DrawRectangle(0, 500, 800, 100, WHITE);

        EndDrawing();


    }

    UnloadTexture(tileset);
    UnloadTexture(corridor);
    CloseWindow();

    return 0;
}
