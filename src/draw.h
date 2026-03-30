#ifndef DRAW_H
#define DRAW_H

#include "game.h"
#include <raylib.h>

void drawGame(Game* g);
void drawOverlay(Game* g);
void drawPacman(Pos p, Dir dir);
void drawGhost(Ghost* gh);
void drawBoard(Game* g);
void drawUI(Game* g);

#endif
