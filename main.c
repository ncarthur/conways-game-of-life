#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#include "raylib.h"

#define TARGET_FPS        60
#define TARGET_DELTA_TIME 0.1f

#define WIDTH  600
#define HEIGHT 600
#define ROWS   100
#define COLS   100

#define BACKGROUND_COLOR ((Color){ 0x20, 0x20, 0x20, 0xFF })
#define FOREGROUND_COLOR RAYWHITE
#define GRID_COLOR       GRAY

#define GRID_THICKNESS 1.0f

#define PAUSE_KEY       KEY_P
#define GRID_KEY        KEY_SPACE
#define TOGGLE_CELL_KEY MOUSE_BUTTON_LEFT

typedef struct {
    bool alive;
} Cell;

void draw_cells(Cell cells[ROWS][COLS], int screen_width, int screen_height)
{
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; j++) {
            if (cells[i][j].alive) {
                DrawRectangle(j*screen_width/COLS,
                              i*screen_height/ROWS,
                              screen_width/COLS,
                              screen_height/ROWS,
                              FOREGROUND_COLOR);
            }
        }
    }
}

void draw_grid(int rows, int cols, int screen_width, int screen_height)
{
    for (int i = 1; i < rows; i++) {
        int y_pos = i*screen_height/rows;
        Vector2 start = (Vector2) {
            .x = 0,
            .y = y_pos,
        };
        Vector2 end = (Vector2) {
            .x = screen_width,
            .y = y_pos,
        };

        DrawLineEx(start, end, GRID_THICKNESS, GRID_COLOR);
    }

    for (int j = 1; j < cols; j++) {
        int x_pos = j*screen_width/cols;
        Vector2 start = (Vector2) {
            .x = x_pos,
            .y = 0,
        };
        Vector2 end = (Vector2) {
            .x = x_pos,
            .y = screen_height,
        };

        DrawLineEx(start, end, GRID_THICKNESS, GRID_COLOR);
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

            if (front[i][left].alive)       alive_neighbors++;
            if (front[i][right].alive)      alive_neighbors++;
            if (front[top][j].alive)        alive_neighbors++;
            if (front[top][left].alive)     alive_neighbors++;
            if (front[top][right].alive)    alive_neighbors++;
            if (front[bottom][j].alive)     alive_neighbors++;
            if (front[bottom][left].alive)  alive_neighbors++;
            if (front[bottom][right].alive) alive_neighbors++;

            bool i_am_alive = front[i][j].alive;

            back[i][j].alive = (alive_neighbors == 3) || (i_am_alive && alive_neighbors == 2);
        }
    }
}

int main(void)
{
    Cell buffer_one[ROWS][COLS] = {0};
    Cell buffer_two[ROWS][COLS] = {0};

    Cell (*front)[ROWS][COLS] = &buffer_one;
    Cell (*back)[ROWS][COLS]  = &buffer_two;

    time_t t;
    time(&t);
    srandom(t);
    
    for (int i = 0; i < ROWS; ++i) {
	for (int j = 0; j < COLS; ++j) {
	    (*front)[i][j].alive = random() < (INT_MAX/4);
	}
    }

    bool grid_hidden = true;
    bool paused      = !true;

    InitWindow(WIDTH, HEIGHT, "Conway's Game of Life");
    SetTargetFPS(TARGET_FPS);

    float frame_time = 0.0f;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(GRID_KEY)) {
            grid_hidden = !grid_hidden;
        }

        if (IsKeyPressed(PAUSE_KEY)) {
            paused = !paused;
        }

        BeginDrawing();
        {
            ClearBackground(BACKGROUND_COLOR);

            if (paused) {
                int mouse_x = GetMouseX();
                int mouse_y = GetMouseY();

                int which_cell_x = mouse_x/(WIDTH/COLS);
                int which_cell_y = mouse_y/(HEIGHT/ROWS);

                if (IsMouseButtonPressed(TOGGLE_CELL_KEY)) {
                    (*front)[which_cell_y][which_cell_x].alive =
                        !(*front)[which_cell_y][which_cell_x].alive;
                } else {
                    DrawRectangle(which_cell_x*(WIDTH/COLS),
                                  which_cell_y*(HEIGHT/ROWS),
                                  WIDTH/COLS,
                                  HEIGHT/ROWS,
                                  GRID_COLOR);
                }
            }

            draw_cells(*front, WIDTH, HEIGHT);

            if (!grid_hidden) {
                draw_grid(ROWS, COLS, WIDTH, HEIGHT);
            }
        }
        EndDrawing();

        if (!paused) {
            if ((frame_time += GetFrameTime()) >= TARGET_DELTA_TIME) {
                apply_the_rules_of_life(*front, *back);

                Cell (*temp)[ROWS][COLS] = front;
                front = back;
                back  = temp;

                frame_time = 0.0f;
            }
        }
    }

    CloseWindow();

    return 0;
}
