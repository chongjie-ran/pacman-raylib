#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

static const char* LEVEL_MAP = 
    "############################"
    "#............##............#"
    "#.####.#####.##.#####.####.#"
    "#.####.#####.##.#####.####.#"
    "#.####.#####.##.#####.####.#"
    "#..........................#"
    "#.####.##.########.##.####.#"
    "#.####.##.########.##.####.#"
    "#......##....##....##......#"
    "######.##### ## #####.######"
    "     #.##### ## #####.#     "
    "     #.##          ##.#     "
    "     #.## ###--### ##.#     "
    "######.## #      # ##.######"
    "      .   #      #   .      "
    "######.## #      # ##.######"
    "     #.## ######## ##.#     "
    "     #.##          ##.#     "
    "     #.## ######## ##.#     "
    "######.## ######## ##.######"
    "#............##............#"
    "#.####.#####.##.#####.####.#"
    "#.####.#####.##.#####.####.#"
    "#.####.#####.##.#####.####.#"
    "#...#..............#...#.#"
    "###.#.##.########.##.#.###"
    "#...#................#...#"
    "#.######.##....##.######.#"
    "#..........#....#..........#"
    "############################";

static Pos ghost_starts[4] = {
    {14.0f * CELL, 11.0f * CELL},
    {13.0f * CELL, 14.0f * CELL},
    {14.0f * CELL, 14.0f * CELL},
    {15.0f * CELL, 14.0f * CELL},
};

static Dir ghost_start_dirs[4] = {DIR_LEFT, DIR_UP, DIR_LEFT, DIR_UP};

void initLevel(Game* g, int level) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            g->board[r][c] = LEVEL_MAP[r * (COLS + 1) + c];

    g->pacman.x = 14.0f * CELL;
    g->pacman.y = 23.0f * CELL;
    g->pac_dir = DIR_NONE;
    g->next_dir = DIR_LEFT;

    for (int i = 0; i < 4; i++) {
        g->ghosts[i].pos.x = ghost_starts[i].x;
        g->ghosts[i].pos.y = ghost_starts[i].y;
        g->ghosts[i].dir = ghost_start_dirs[i];
        g->ghosts[i].type = (GhostType)i;
        g->ghosts[i].speed = (i == 0 ? 2.5f : 2.0f) + level * 0.2f;
        g->ghosts[i].frightened = false;
        g->ghosts[i].eaten = false;
    }

    g->dots_eaten = 0;
    g->frightened_timer = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (g->board[r][c] == '.' || g->board[r][c] == 'o')
                g->dots_eaten++;
}

void initGame(Game* g, int level) {
    g->score = 0;
    g->lives = 3;
    g->level = level;
    g->state = STATE_PLAYING;
    initLevel(g, level);
}

bool isWall(Game* g, int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return true;
    return g->board[r][c] == '#';
}

static bool isCenterAligned(Pos p) {
    float cx = (int)(p.x / CELL) * CELL + CELL / 2.0f;
    float cy = (int)(p.y / CELL) * CELL + CELL / 2.0f;
    return fabsf(p.x - cx) < 2.0f && fabsf(p.y - cy) < 2.0f;
}

static void normalizeDir(Dir d, float* dx, float* dy) {
    *dx = *dy = 0;
    if (d == DIR_UP) *dy = -1;
    if (d == DIR_DOWN) *dy = 1;
    if (d == DIR_LEFT) *dx = -1;
    if (d == DIR_RIGHT) *dx = 1;
}

Pos getTarget(Game* g, Ghost* gh) {
    Pos target = {0, 0};
    if (gh->frightened) return target;
    if (gh->eaten) {
        target.x = 14 * CELL;
        target.y = 14 * CELL;
        return target;
    }

    switch (gh->type) {
        case GHOST_RED:
            target.x = g->pacman.x;
            target.y = g->pacman.y;
            break;
        case GHOST_PINK:
            target.x = g->pacman.x;
            target.y = g->pacman.y;
            switch (g->pac_dir) {
                case DIR_UP:    target.y -= 4 * CELL; break;
                case DIR_DOWN:  target.y += 4 * CELL; break;
                case DIR_LEFT:  target.x -= 4 * CELL; break;
                case DIR_RIGHT: target.x += 4 * CELL; break;
                default: break;
            }
            break;
        case GHOST_CYAN: {
            target.x = g->pacman.x;
            target.y = g->pacman.y;
            switch (g->pac_dir) {
                case DIR_UP:    target.y -= 4 * CELL; break;
                case DIR_DOWN:  target.y += 4 * CELL; break;
                case DIR_LEFT:  target.x -= 4 * CELL; break;
                case DIR_RIGHT: target.x += 4 * CELL; break;
                default: break;
            }
            float dx = target.x - g->ghosts[0].pos.x;
            float dy = target.y - g->ghosts[0].pos.y;
            target.x = g->pacman.x + 2 * dx;
            target.y = g->pacman.y + 2 * dy;
            break;
        }
        case GHOST_ORANGE: {
            float dx = g->pacman.x - gh->pos.x;
            float dy = g->pacman.y - gh->pos.y;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist > 8 * CELL) {
                target.x = g->pacman.x;
                target.y = g->pacman.y;
            } else {
                target.x = 0;
                target.y = 0;
            }
            break;
        }
    }
    return target;
}

Dir getBestDir(Game* g, Ghost* gh) {
    Pos target = getTarget(g, gh);
    int row = (int)(gh->pos.y / CELL);
    int col = (int)(gh->pos.x / CELL);
    Dir best_dir = gh->dir;
    float best_dist = 1e9f;
    Dir try_dirs[4] = {DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT};
    Dir opposite = (Dir)((gh->dir + 1) % 2 == 0 ? gh->dir + 1 : gh->dir - 1);

    for (int i = 0; i < 4; i++) {
        Dir d = try_dirs[i];
        if (d == opposite) continue;
        int nr = row, nc = col;
        switch (d) {
            case DIR_UP: nr--; break;
            case DIR_DOWN: nr++; break;
            case DIR_LEFT: nc--; break;
            case DIR_RIGHT: nc++; break;
            default: break;
        }
        if (isWall(g, nr, nc)) continue;
        float tx = nc * CELL + CELL / 2.0f;
        float ty = nr * CELL + CELL / 2.0f;
        float dist = (tx - target.x) * (tx - target.x) + (ty - target.y) * (ty - target.y);
        if (dist < best_dist) {
            best_dist = dist;
            best_dir = d;
        }
    }
    return best_dir;
}

bool movePacman(Game* g) {
    Pos p = g->pacman;
    float dx = 0, dy = 0;
    normalizeDir(g->next_dir, &dx, &dy);
    int nr = (int)(p.y / CELL) + (int)dy;
    int nc = (int)(p.x / CELL) + (int)dx;
    if (!isWall(g, nr, nc)) {
        g->pac_dir = g->next_dir;
    }

    normalizeDir(g->pac_dir, &dx, &dy);
    float speed = 3.0f;
    Pos np = {p.x + dx * speed, p.y + dy * speed};
    int nnr = (int)(np.y / CELL);
    int nnc = (int)(np.x / CELL);
    if (!isWall(g, nnr, nnc)) {
        g->pacman = np;
        if (g->pacman.x < 0) g->pacman.x = COLS * CELL;
        if (g->pacman.x > COLS * CELL) g->pacman.x = 0;
    }

    int r = (int)(g->pacman.y / CELL);
    int c = (int)(g->pacman.x / CELL);
    if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
        if (g->board[r][c] == '.') {
            g->board[r][c] = ' ';
            g->score += 10;
        } else if (g->board[r][c] == 'o') {
            g->board[r][c] = ' ';
            g->score += 50;
            for (int i = 0; i < 4; i++) {
                if (!g->ghosts[i].eaten) {
                    g->ghosts[i].frightened = true;
                }
            }
            g->frightened_timer = 8000;
        }
    }
    return true;
}

void moveGhosts(Game* g, int dt_ms) {
    (void)dt_ms;
    for (int i = 0; i < 4; i++) {
        Ghost* gh = &g->ghosts[i];
        if (gh->eaten) {
            gh->speed = 4.0f;
        } else if (gh->frightened) {
            gh->speed = 1.5f;
        } else {
            gh->speed = 2.0f + g->level * 0.2f;
        }

        Pos p = gh->pos;
        float dx = 0, dy = 0;
        normalizeDir(gh->dir, &dx, &dy);
        float spd = gh->speed;
        Pos np = {p.x + dx * spd, p.y + dy * spd};
        int nnr = (int)(np.y / CELL);
        int nnc = (int)(np.x / CELL);

        if (isWall(g, nnr, nnc) || isCenterAligned(gh->pos)) {
            if (!gh->frightened || (rand() % 4 == 0)) {
                gh->dir = getBestDir(g, gh);
            } else {
                Dir dirs[4] = {DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT};
                Dir opposite = (Dir)((gh->dir + 1) % 2 == 0 ? gh->dir + 1 : gh->dir - 1);
                Dir candidates[3];
                int cnt = 0;
                for (int k = 0; k < 4; k++) {
                    if (dirs[k] == opposite) continue;
                    int tr = (int)(gh->pos.y / CELL);
                    int tc = (int)(gh->pos.x / CELL);
                    switch (dirs[k]) {
                        case DIR_UP: tr--; break;
                        case DIR_DOWN: tr++; break;
                        case DIR_LEFT: tc--; break;
                        case DIR_RIGHT: tc++; break;
                        default: break;
                    }
                    if (!isWall(g, tr, tc)) candidates[cnt++] = dirs[k];
                }
                if (cnt > 0) gh->dir = candidates[rand() % cnt];
            }
            normalizeDir(gh->dir, &dx, &dy);
            np = (Pos){gh->pos.x + dx * spd, gh->pos.y + dy * spd};
        }

        gh->pos = np;
        if (gh->pos.x < 0) gh->pos.x = COLS * CELL;
        if (gh->pos.x > COLS * CELL) gh->pos.x = 0;

        if (gh->eaten) {
            int gr = (int)(gh->pos.y / CELL);
            int gc = (int)(gh->pos.x / CELL);
            if (abs(gr - 14) <= 1 && abs(gc - 14) <= 1) {
                gh->eaten = false;
                gh->frightened = false;
            }
        }
    }
}

bool checkCollisions(Game* g) {
    float px = g->pacman.x, py = g->pacman.y;
    for (int i = 0; i < 4; i++) {
        Ghost* gh = &g->ghosts[i];
        float gx = gh->pos.x, gy = gh->pos.y;
        float dist = sqrtf((px - gx) * (px - gx) + (py - gy) * (py - gy));
        if (dist < CELL * 0.8f) {
            if (gh->frightened && !gh->eaten) {
                gh->eaten = true;
                gh->frightened = false;
                g->score += 200;
            } else if (!gh->eaten) {
                g->lives--;
                if (g->lives <= 0) {
                    g->state = STATE_GAMEOVER;
                } else {
                    g->pacman.x = 14.0f * CELL;
                    g->pacman.y = 23.0f * CELL;
                    g->pac_dir = DIR_LEFT;
                    g->next_dir = DIR_LEFT;
                    for (int j = 0; j < 4; j++) {
                        g->ghosts[j].pos = ghost_starts[j];
                        g->ghosts[j].dir = ghost_start_dirs[j];
                        g->ghosts[j].frightened = false;
                        g->ghosts[j].eaten = false;
                    }
                }
                return true;
            }
        }
    }

    int remaining = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (g->board[r][c] == '.' || g->board[r][c] == 'o')
                remaining++;
    if (remaining == 0) {
        g->state = STATE_WIN;
    }
    return false;
}

void updateFrightened(Game* g, int dt_ms) {
    (void)dt_ms;
    if (g->frightened_timer > 0) {
        g->frightened_timer -= dt_ms;
        if (g->frightened_timer <= 0) {
            for (int i = 0; i < 4; i++) {
                g->ghosts[i].frightened = false;
            }
        }
    }
}
