#include <stdlib.h>
#include <raylib.h>
#include <raymath.h>
#include <time.h>

// should always be in some 8:6 ratio because of window dims
#define COLS 8
#define ROWS 6

const int win_width = 800;
const int win_height = 600;
const int cell_width = win_width / COLS;
const int cell_height = win_height / ROWS;

typedef struct {
    int i;
    int j;
    bool contains_mine;
    bool revealed;
} Cell;

Cell grid[ROWS][COLS];

void cell_draw(Cell cell);

int main(void)
{

    srand(time(NULL));

    InitWindow(win_width, win_height, "Minesweeper raylib");

    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            grid[i][j] = (Cell) { .i = i, .j = j };
        }
    }

    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse_pos = GetMousePosition();
        }

        BeginDrawing();
        ClearBackground(BLACK);

        for (int i = 0; i < COLS; i++) {
            for (int j = 0; j < ROWS; j++) {
                cell_draw(grid[i][j]);
            }
        }



        EndDrawing();
    }

    CloseWindow();

    return 0;
}


void cell_draw(Cell cell)
{
    DrawRectangleLines(cell.i * cell_height, cell.j * cell_width, cell_width, cell_height, RAYWHITE);
}
