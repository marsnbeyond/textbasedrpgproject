/* main.c - program entry point. The whole game runs from game_start(). */
#include "game.h"
#include "io.h"

int main(void)
{
    io_init();
    game_start();          /* title screen -> menu -> game; never returns */
    for (;;) { }
}
