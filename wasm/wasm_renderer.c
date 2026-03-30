// wasm_renderer.c - Pac-Man WASM export functions
// Emscripten: compile with emcc game.c wasm_renderer.c -o pacman.js ...

#include <emscripten/emscripten.h>
#include "../src/game.h"
#include <stdlib.h>

static Game g;
static int current_dir = DIR_NONE;
static unsigned int last_update = 0;

// Emscripten requires these to avoid tree-shaking
void EMSCRIPTEN_KEEPALIVE init_game(int level) {
    initGame(&g, level);
    last_update = 0;
}

void EMSCRIPTEN_KEEPALIVE update_game(int dt_ms) {
    updateFrightened(&g, dt_ms);
    movePacman(&g);
    moveGhosts(&g, dt_ms);
    checkCollisions(&g);
    last_update += dt_ms;
}

int EMSCRIPTEN_KEEPALIVE get_game_state(void) { return (int)g.state; }
int EMSCRIPTEN_KEEPALIVE get_score(void) { return g.score; }
int EMSCRIPTEN_KEEPALIVE get_lives(void) { return g.lives; }
int EMSCRIPTEN_KEEPALIVE get_dots_eaten(void) { return g.dots_eaten; }
int EMSCRIPTEN_KEEPALIVE get_level(void) { return g.level; }

// Pacman position
float EMSCRIPTEN_KEEPALIVE get_pacman_x(void) { return g.pacman.x; }
float EMSCRIPTEN_KEEPALIVE get_pacman_y(void) { return g.pacman.y; }
int EMSCRIPTEN_KEEPALIVE get_pacman_dir(void) { return (int)g.pac_dir; }

// Ghost accessors
int EMSCRIPTEN_KEEPALIVE get_ghost_count(void) { return 4; }

float EMSCRIPTEN_KEEPALIVE get_ghost_x(int i) {
    if (i < 0 || i >= 4) return 0;
    return g.ghosts[i].pos.x;
}

float EMSCRIPTEN_KEEPALIVE get_ghost_y(int i) {
    if (i < 0 || i >= 4) return 0;
    return g.ghosts[i].pos.y;
}

int EMSCRIPTEN_KEEPALIVE get_ghost_type(int i) {
    if (i < 0 || i >= 4) return 0;
    return (int)g.ghosts[i].type;
}

int EMSCRIPTEN_KEEPALIVE get_ghost_frightened(int i) {
    if (i < 0 || i >= 4) return 0;
    return g.ghosts[i].frightened ? 1 : 0;
}

int EMSCRIPTEN_KEEPALIVE get_ghost_eaten(int i) {
    if (i < 0 || i >= 4) return 0;
    return g.ghosts[i].eaten ? 1 : 0;
}

int EMSCRIPTEN_KEEPALIVE get_ghost_dir(int i) {
    if (i < 0 || i >= 4) return DIR_NONE;
    return (int)g.ghosts[i].dir;
}

// Board
int EMSCRIPTEN_KEEPALIVE get_board_cell(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return '#';
    return (int)(unsigned char)g.board[r][c];
}

// Input
void EMSCRIPTEN_KEEPALIVE set_dir(int dir) {
    if (dir >= DIR_NONE && dir <= DIR_RIGHT) {
        g.next_dir = (Dir)dir;
    }
}

void EMSCRIPTEN_KEEPALIVE reset_game(void) {
    initGame(&g, g.level);
    last_update = 0;
}

// Dimensions
int EMSCRIPTEN_KEEPALIVE get_cols(void) { return COLS; }
int EMSCRIPTEN_KEEPALIVE get_rows(void) { return ROWS; }
int EMSCRIPTEN_KEEPALIVE get_cell(void) { return CELL; }
int EMSCRIPTEN_KEEPALIVE get_frightened_timer(void) { return g.frightened_timer; }
