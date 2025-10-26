#include "snake.h"

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

void print_frame(t_game *game)
{
    vector pos;
    pos.y = 0;
    pos.x = 0;

    system("clear");
    for (int i = 0; i < WIDTH + 2; i++)
        write(1, "@", 1);
    write(1, "\n", 1);
    while (pos.y < HEIGHT)
    {
        write(1, "@", 1);
        while (pos.x < WIDTH)
        {
            write(1, &MAP[coord_to_index(pos, WIDTH)], 1);
            pos.x++;
        }
        write(1, "@", 1);
        write(1, "\n", 1);
        pos.y++;
        pos.x = 0;
    }
    for (int i = 0; i < WIDTH + 2; i++)
        write(1, "@", 1);
    write(1, "\n", 1);
}

void print_game_over(t_game *game)
{
    printf("GAME OVER! SCORE %d\n", SNAKE_SIZE - SNAKE_START_SIZE);
}

void print_win(t_game *game)
{
    printf("YOU WON! SCORE %d\n", SNAKE_SIZE - SNAKE_START_SIZE);
}