#include <stdbool.h>
#include <stdio.h>

#include "raylib.h"

#define TARGET_FPS 10

#define WIDTH  600
#define HEIGHT 600

#define ROWS 15
#define COLS 15

#define REC_WIDTH  (WIDTH/COLS)
#define REC_HEIGHT (HEIGHT/ROWS)

#define GRID_THICKNESS 1.0f

#define BACKGROUND_COLOR ((Color){ 0x20, 0x20, 0x20, 0xFF })
#define FOREGROUND_COLOR RAYWHITE

typedef struct {
    Rectangle rect;
    bool alive;
} Cell;

void init_cells(Cell cells[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cells[i][j] = (Cell) {
                .rect = (Rectangle) {
                    .x = j*REC_WIDTH,
                    .y = i*REC_HEIGHT,
                    .width  = REC_WIDTH,
                    .height = REC_HEIGHT,
                },
                .alive = false,
            };
        }
    }
}

void clear_cells(Cell cells[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cells[i][j].alive = false;
        }
    }
}


void draw_cells(Cell cells[ROWS][COLS])
{
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; j++) {
            if (cells[i][j].alive) {
                DrawRectangleRec(cells[i][j].rect, FOREGROUND_COLOR);
            }
        }
    }
}

void draw_grid(int rows, int cols, int screen_width, int screen_height)
{
    for (int i = 1; i < rows; i++) {
        int y_pos = i*REC_HEIGHT;
        Vector2 start = (Vector2) {
            .x = 0,
            .y = y_pos,
        };
        Vector2 end = (Vector2) {
            .x = screen_width,
            .y = y_pos,
        };

        DrawLineEx(start, end, GRID_THICKNESS, GRAY);
    }

    for (int j = 1; j < cols; j++) {
        int x_pos = j*REC_WIDTH;
        Vector2 start = (Vector2) {
            .x = x_pos,
            .y = 0,
        };
        Vector2 end = (Vector2) {
            .x = x_pos,
            .y = screen_height,
        };

        DrawLineEx(start, end, GRID_THICKNESS, GRAY);
    }
}

// From: https://en.wikipedia.org/wiki/Conway's_Game_of_Life
// 1. Any live cell with fewer than two live neighbors dies.
// 2. Any live cell with two or three live neighbors lives on to the next generation.
// 3. Any live cell with more than three live neighbours dies.
// 4. Any dead cell with exactly three live neighbours becomes a live cell.
void apply_the_rules_of_life(Cell front[ROWS][COLS], Cell back[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;

            int top    = (i-1) < 0 ? ROWS-1 : i-1;
            int bottom = (i+1)%ROWS;
            int left   = (j-1) < 0 ? COLS-1 : j-1;
            int right  = (j+1)%COLS;

            if (front[i][left].alive) alive_neighbors++;
            if (front[i][right].alive) alive_neighbors++;
            if (front[top][j].alive) alive_neighbors++;
            if (front[top][left].alive) alive_neighbors++;
            if (front[top][right].alive) alive_neighbors++;
            if (front[bottom][j].alive) alive_neighbors++;
            if (front[bottom][left].alive) alive_neighbors++;
            if (front[bottom][right].alive) alive_neighbors++;

            bool i_am_alive = front[i][j].alive;

            // This logic used to be more complicated, but I was able to simplify it using the fact that the back[i][j] cell is always dead when you reach this point.
            if (alive_neighbors == 3) {
                back[i][j].alive = true;
            }
            
            if (i_am_alive && alive_neighbors == 2) {
                back[i][j].alive = true;
            }
        }
    }
}

Cell buffer_one[ROWS][COLS];
Cell buffer_two[ROWS][COLS];

int main(void)
{
    SetTargetFPS(TARGET_FPS);

    init_cells(buffer_one);
    init_cells(buffer_two);

    buffer_one[0][1].alive = true;
    buffer_one[1][2].alive = true;
    buffer_one[2][0].alive = true;
    buffer_one[2][1].alive = true;
    buffer_one[2][2].alive = true;

    Cell (*front)[ROWS][COLS] = &buffer_one;
    Cell (*back)[ROWS][COLS]  = &buffer_two;


    bool hide_grid = false;
    bool animation_paused = false;


    InitWindow(WIDTH, HEIGHT, "Conway's Game of Life");
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) {
            hide_grid = !hide_grid;
        }

        if (IsKeyPressed(KEY_P)) {
            animation_paused = !animation_paused;
        }

        BeginDrawing();
        {
            ClearBackground(BACKGROUND_COLOR);
            draw_cells(*front);
            if (!hide_grid) {
                draw_grid(ROWS, COLS, WIDTH, HEIGHT);
            }
        }
        EndDrawing();

        if (!animation_paused) {
            apply_the_rules_of_life(*front, *back);

            Cell (*temp)[ROWS][COLS] = front;
            front = back;
            back = temp;

            clear_cells(*back);
        }
    }

    CloseWindow();

    return 0;
}
