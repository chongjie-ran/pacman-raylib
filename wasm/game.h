#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#define COLS 28
#define ROWS 31
#define CELL 24

#define PAC_R 10.0f

// Directions
typedef enum { DIR_NONE, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Dir;

// Ghost types
typedef enum { GHOST_RED, GHOST_PINK, GHOST_CYAN, GHOST_ORANGE } GhostType;

// Game states
typedef enum { STATE_MENU, STATE_PLAYING, STATE_WIN, STATE_GAMEOVER, STATE_PAUSED } GameState;

// Position
typedef struct { float x, y; } Pos;

// Ghost
typedef struct {
    Pos pos;
    Dir dir;
    GhostType type;
    float speed;
    bool frightened; // blue/frightened mode
    bool eaten;
} Ghost;

// Game
typedef struct {
    char board[ROWS][COLS];
    Pos pacman;
    Dir pac_dir, next_dir;
    Ghost ghosts[4];
    int score, lives;
    int dots_eaten;
    int frightened_timer; // ms
    GameState state;
    int level;
} Game;

// Init
void initGame(Game* g, int level);
void initLevel(Game* g, int level);

// Logic
bool canMove(Game* g, Pos p, Dir d);
bool movePacman(Game* g);
void moveGhosts(Game* g, int dt_ms);
bool checkCollisions(Game* g);
void updateFrightened(Game* g, int dt_ms);

#endif
