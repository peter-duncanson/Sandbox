#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include <deque>

using namespace std;

Color green = {173, 204, 96, 255};
Color dark_green = {43, 51, 24, 255};

int cell_size = 30;
int cell_count = 25;
int offset = 75;

double last_update_time = 0;

bool event_trigger(double interval) {
    double current_time = GetTime();
    if (current_time - last_update_time >= interval) {
        last_update_time = current_time;
        return true;
    }
    return false;
}

bool element_in_deque(Vector2 element, deque<Vector2> deque) {
    for (unsigned int i = 0; i < deque.size(); i++) {
        if (Vector2Equals(deque[i], element)) {
            return true;
        }
    }
    return false;
}

class Snake {
    public:
        deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        Vector2 dir = {1, 0};
        bool add_segment = false;

        void draw(void) {
            for (unsigned int i = 0; i < body.size(); i++) {
                float x = body[i].x;
                float y = body[i].y;
                Rectangle segment = Rectangle{offset + x * cell_size, offset + y * cell_size, (float)cell_size, (float)cell_size};
                DrawRectangleRounded(segment, 0.5, 6, dark_green);
            }
        }

        void update_pos(void) {
            body.push_front(Vector2Add(body[0], dir));

            if (add_segment == true) {
                add_segment = false;
            }
            else {
                body.pop_back();
            }
        }

        void reset(void) {
            body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
            dir = {1, 0};
        }
};

class Food {
    public:
        Vector2 pos;
        Texture2D texture;

        Food(deque<Vector2> snake_body) {
            Image image = LoadImage("assets/food.png");
            texture = LoadTextureFromImage(image);
            UnloadImage(image);
            pos = generate_random_pos(snake_body);
        }

        void draw() {
            DrawTexture(texture, offset + pos.x * cell_size, offset + pos.y * cell_size, WHITE);
        }

        Vector2 generate_random_cell(void) {
            float x = GetRandomValue(0, cell_count - 1);
            float y = GetRandomValue(0, cell_count - 1);
            return (Vector2){x, y};
        }

        Vector2 generate_random_pos(deque<Vector2> snake_body) {
            Vector2 pos = generate_random_cell();
            while (element_in_deque(pos, snake_body)) {
                pos = generate_random_cell();
            }
            return pos;
        }

        ~Food() {
            UnloadTexture(texture);
        }
};

class Game {
    public:
        Snake snake = Snake();
        Food food = Food(snake.body);

        bool run = true;
        int score = 0;

        Sound eat_sound;
        Sound wall_sound;

        Game() {
            InitAudioDevice();
            eat_sound = LoadSound("assets/eat.mp3");
            wall_sound = LoadSound("assets/wall.mp3");
        }

        void draw(void) {
            food.draw();
            snake.draw();
        }

        void update(void) {
            if (run) {
                snake.update_pos();
                check_food_collision();
                check_edge_collision();
                check_tail_collision();
            }
        }

        void check_food_collision(void) {
            if (Vector2Equals(snake.body[0], food.pos)) {
                food.pos = food.generate_random_pos(snake.body);
                snake.add_segment = true;
                score++;
                PlaySound(eat_sound);
            }
        }

        void check_edge_collision(void) {
            if (snake.body[0].x == cell_count || snake.body[0].x == -1) {
                game_over();
                PlaySound(wall_sound);
            }
            if (snake.body[0].y == cell_count || snake.body[0].y == -1) {
                game_over();
                PlaySound(wall_sound);
            }
        }

        void check_tail_collision(void) {
            deque<Vector2> headless_body = snake.body;
            headless_body.pop_front();

            if (element_in_deque(snake.body[0], headless_body)) {
                game_over();
            }
        }

        void game_over() {
            snake.reset();
            food.pos = food.generate_random_pos(snake.body);
            run = false;
            score = 0;
        }

        ~Game() {
            UnloadSound(eat_sound);
            UnloadSound(wall_sound);
            CloseAudioDevice();
        }
};

int main(void) {
    cout << "Starting game" << endl;

    InitWindow(2 * offset + cell_size * cell_count, 2 * offset + cell_size * cell_count, "Snake");
    SetTargetFPS(60);

    Game game = Game();

    while (!WindowShouldClose()) {
        BeginDrawing();

        if (event_trigger(0.2)) {
            game.update();
        }

        if (IsKeyPressed(KEY_UP) && game.snake.dir.y != 1) {
            game.snake.dir = {0, -1};
            game.run = true;
        }

        if (IsKeyPressed(KEY_DOWN) && game.snake.dir.y != -1) {
            game.snake.dir = {0, 1};
            game.run = true;
        }

        if (IsKeyPressed(KEY_LEFT) && game.snake.dir.x != 1) {
            game.snake.dir = {-1, 0};
            game.run = true;
        }

        if (IsKeyPressed(KEY_RIGHT) && game.snake.dir.x != -1) {
            game.snake.dir = {1, 0};
            game.run = true;
        }

        // draw
        ClearBackground(green);
        DrawRectangleLinesEx(Rectangle{
                (float)offset - 5,
                (float)offset - 5,
                (float)cell_size * cell_count + 10,
                (float)cell_size * cell_count + 10
                },
                5, 
                dark_green
        );

        DrawText("SNAKE", offset - 5, 20, 40, dark_green);
        DrawText(TextFormat("SCORE: %d", game.score), offset - 5, offset + cell_size * cell_count + 10, 40, dark_green);

        game.draw();

        EndDrawing();
    }

    return 0;
}
