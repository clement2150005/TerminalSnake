#include "snake.h"

#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

int main()
{
    t_game  game;

    if (init(&game) == ALLOCATION_FAILURE)
        return ALLOCATION_FAILURE;

    struct termios orig;
	enable_raw_mode(&orig);

    int ret = game_loop(&game);
    if (ret == GAME_OVER)
        print_game_over(&game);
    if (ret == WIN)
        print_win(&game);

    free(game.snake_body);
    free(game.map);
	disable_raw_mode(&orig);
    return OK;
}

//todo
//gameover
//win
