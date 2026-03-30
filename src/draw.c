#include "draw.h"
#include <stdio.h>
#include <math.h>

#define WINDOW_W (COLS * CELL)
#define WINDOW_H (ROWS * CELL + 60)

static Color CLR_WALL = (Color){33, 33, 166, 255};
static Color CLR_DOT = (Color){255, 183, 174, 255};
static Color CLR_POWER = (Color){255, 183, 174, 255};
static Color CLR_PACMAN = (Color){255, 255, 0, 255};
static Color CLR_GHOST_RED = (Color){255, 84, 85, 255};
static Color CLR_GHOST_PINK = (Color){255, 183, 223, 255};
static Color CLR_GHOST_CYAN = (Color){84, 255, 255, 255};
static Color CLR_GHOST_ORANGE = (Color){255, 183, 85, 255};
static Color CLR_GHOST_FRIGHTENED = (Color){33, 33, 255, 255};
static Color CLR_GHOST_EATEN = (Color){100, 100, 100, 255};
static Color CLR_TEXT = (Color){255, 255, 255, 255};

void drawBoard(Game* g) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char cell = g->board[r][c];
            int x = c * CELL;
            int y = r * CELL;
            if (cell == '#') {
                DrawRectangle(x + 1, y + 1, CELL - 2, CELL - 2, CLR_WALL);
            } else if (cell == '.') {
                DrawCircle(x + CELL/2, y + CELL/2, 2, CLR_DOT);
            } else if (cell == 'o') {
                DrawCircle(x + CELL/2, y + CELL/2, 5, CLR_POWER);
            }
        }
    }
}

void drawPacman(Pos p, Dir dir) {
    float x = p.x + CELL/2;
    float y = p.y + CELL/2;
    float r = PAC_R;
    float startAngle = 0.0f;
    float endAngle = 0.0f;
    switch (dir) {
        case DIR_RIGHT: startAngle = 30.0f; endAngle = 330.0f; break;
        case DIR_LEFT:  startAngle = 210.0f; endAngle = 150.0f; break;
        case DIR_UP:    startAngle = 300.0f; endAngle = 240.0f; break;
        case DIR_DOWN:  startAngle = 120.0f; endAngle = 60.0f; break;
        default: startAngle = 30.0f; endAngle = 330.0f; break;
    }
    DrawCircleSector((Vector2){x, y}, r, startAngle, endAngle, 0, CLR_PACMAN);
    DrawCircleSector((Vector2){x, y}, r, startAngle + 180.0f, endAngle + 180.0f, 0, CLR_PACMAN);
}

void drawGhost(Ghost* gh) {
    float x = gh->pos.x + CELL/2;
    float y = gh->pos.y + CELL/2;
    float r = CELL/2 - 2;

    Color bodyColor;
    if (gh->eaten) {
        bodyColor = CLR_GHOST_EATEN;
    } else if (gh->frightened) {
        bodyColor = CLR_GHOST_FRIGHTENED;
    } else {
        switch (gh->type) {
            case GHOST_RED:    bodyColor = CLR_GHOST_RED; break;
            case GHOST_PINK:   bodyColor = CLR_GHOST_PINK; break;
            case GHOST_CYAN:   bodyColor = CLR_GHOST_CYAN; break;
            case GHOST_ORANGE: bodyColor = CLR_GHOST_ORANGE; break;
        }
    }

    // Body (semi-circle top + wavy bottom)
    DrawCircle(x, y - 2, r, bodyColor);
    DrawRectangle(x - r, y - 2, r*2, r + 2, bodyColor);

    // Wavy bottom
    float wave_y = y + r - 2;
    for (int i = 0; i < 3; i++) {
        float wx = x - r + i * r + r/2;
        DrawTriangle(
            (Vector2){wx - r/2, wave_y},
            (Vector2){wx + r/2, wave_y},
            (Vector2){wx, wave_y + 6},
            bodyColor
        );
    }

    // Eyes
    if (!gh->eaten) {
        DrawCircle(x - 5, y - 4, 4, WHITE);
        DrawCircle(x + 5, y - 4, 4, WHITE);
        if (gh->frightened) {
            // Frightened face: wavy mouth
            DrawCircle(x - 5, y - 4, 2, BLACK);
            DrawCircle(x + 5, y - 4, 2, BLACK);
            DrawLine(x - 6, y + 4, x - 3, y + 2, BLACK);
            DrawLine(x - 3, y + 2, x, y + 4, BLACK);
            DrawLine(x, y + 4, x + 3, y + 2, BLACK);
            DrawLine(x + 3, y + 2, x + 6, y + 4, BLACK);
        } else {
            // Normal eyes - pupils follow direction
            float px = 2, py = 0;
            switch (gh->dir) {
                case DIR_LEFT: px = -2; break;
                case DIR_RIGHT: px = 2; break;
                case DIR_UP: py = -2; break;
                case DIR_DOWN: py = 2; break;
                default: break;
            }
            DrawCircle(x - 5 + px, y - 4 + py, 2, BLACK);
            DrawCircle(x + 5 + px, y - 4 + py, 2, BLACK);
        }
    } else {
        // Eaten: just eyes
        DrawRectangle(x - 7, y - 6, 4, 5, WHITE);
        DrawRectangle(x + 3, y - 6, 4, 5, WHITE);
    }
}

void drawUI(Game* g) {
    char score_str[32];
    char lives_str[16];
    snprintf(score_str, sizeof(score_str), "SCORE: %d", g->score);
    snprintf(lives_str, sizeof(lives_str), "LIVES: %d", g->lives);

    DrawText(score_str, 10, ROWS * CELL + 10, 20, CLR_TEXT);
    DrawText(lives_str, WINDOW_W - 120, ROWS * CELL + 10, 20, CLR_TEXT);

    if (g->frightened_timer > 0) {
        const char* mode = "FRIGHTENED!";
        int tw = MeasureText(mode, 18);
        DrawText(mode, (WINDOW_W - tw)/2, ROWS * CELL + 12, 18, (Color){33,33,255,255});
    }
}

void drawGame(Game* g) {
    drawBoard(g);

    // Draw ghosts
    for (int i = 0; i < 4; i++) {
        drawGhost(&g->ghosts[i]);
    }

    // Draw Pacman
    drawPacman(g->pacman, g->pac_dir);

    // Draw UI
    drawUI(g);
}

void drawOverlay(Game* g) {
    const char* msg = NULL;
    Color msgColor = WHITE;
    switch (g->state) {
        case STATE_WIN:
            msg = "YOU WIN!";
            msgColor = (Color){0, 255, 0, 255};
            break;
        case STATE_GAMEOVER:
            msg = "GAME OVER";
            msgColor = (Color){255, 80, 80, 255};
            break;
        case STATE_PAUSED:
            msg = "PAUSED - Press P";
            msgColor = (Color){255, 255, 0, 255};
            break;
        default:
            return;
    }

    DrawRectangle(0, 0, WINDOW_W, WINDOW_H, (Color){0, 0, 0, 180});
    int tw = MeasureText(msg, 36);
    DrawText(msg, (WINDOW_W - tw)/2, WINDOW_H/2 - 60, 36, msgColor);

    if (g->state == STATE_WIN || g->state == STATE_GAMEOVER) {
        const char* sub = "Press R to Restart";
        int sw = MeasureText(sub, 20);
        DrawText(sub, (WINDOW_W - sw)/2, WINDOW_H/2, 20, WHITE);
    }
}
