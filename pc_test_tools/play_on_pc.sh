#!/bin/sh
# Build and play the game in a Linux / macOS / WSL terminal (needs gcc). Not needed for the board.
cd "$(dirname "$0")"
S=../RPG_STM32
gcc -std=c11 -Wall -Wextra -I$S/inc pc_stubs.c $S/src/main.c $S/src/game.c $S/src/puzzles.c $S/src/io.c $S/src/text.c $S/src/art.c -o rpg_pc && ./rpg_pc
