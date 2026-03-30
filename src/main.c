#include "game.h"
#include "draw.h"
#include <raylib.h>

#define WINDOW_W (COLS * CELL)
#define WINDOW_H (ROWS * CELL + 60)

int main() {
    InitWindow(WINDOW_W, WINDOW_H, "Pac-Man - Raylib");
    SetTargetFPS(60);

    Game game;
    initGame(&game, 1);

    double last_time = GetTime();

    while (!WindowShouldClose()) {
        double now = GetTime();
        int dt_ms = (int)((now - last_time) * 1000.0);
        last_time = now;

        if (game.state == STATE_PLAYING) {
            // Input
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) game.next_dir = DIR_UP;
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) game.next_dir = DIR_DOWN;
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) game.next_dir = DIR_LEFT;
            if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) game.next_dir = DIR_RIGHT;
            if (IsKeyPressed(KEY_P)) game.state = STATE_PAUSED;

            movePacman(&game);
            moveGhosts(&game, dt_ms);
            checkCollisions(&game);
            updateFrightened(&game, dt_ms);

        } else if (game.state == STATE_PAUSED) {
            if (IsKeyPressed(KEY_P)) game.state = STATE_PLAYING;

        } else if (game.state == STATE_WIN || game.state == STATE_GAMEOVER) {
            if (IsKeyPressed(KEY_R)) initGame(&game, game.state == STATE_WIN ? game.level + 1 : 1);
        }

        BeginDrawing();
        ClearBackground(BLACK);
        drawGame(&game);
        drawOverlay(&game);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
