#include <stdio.h>

#define ROWS 10
#define COLS 5

int main(void)
{
    int grid[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = i * j;
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%2d ", grid[i][j]);
        }
        puts("");
    }

    return 0;
}
