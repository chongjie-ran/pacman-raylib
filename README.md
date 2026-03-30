# Pac-Man - Raylib

Classic Pac-Man game built with Raylib.

## Build

```bash
gcc src/main.c src/game.c src/draw.c -o pacman_raylib \
    -Wall -Wextra -O2 \
    -I$(brew --prefix)/include -L$(brew --prefix)/lib \
    -lraylib -lm
```

## Controls

- Arrow keys / WASD: Move Pac-Man
- P: Pause
- R: Restart

## Features

- Classic Pac-Man maze layout
- 4 AI ghosts with different behaviors:
  - **Red (Blinky)**: Directly chases Pac-Man
  - **Pink (Pinky)**: Targets 4 tiles ahead of Pac-Man
  - **Cyan (Inky)**: Uses complex targeting relative to Red
  - **Orange (Clyde)**: Chases when far, scatters when near
- Power pellets (blue dots) - ghosts turn blue and can be eaten
- Frightened mode with timer
- Score system: dots=10pts, power pellets=50pts, ghosts=200pts
- 3 lives system
- Level progression (ghosts speed up)
- Tunnel wrapping
