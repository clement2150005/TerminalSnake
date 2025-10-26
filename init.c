#include "snake.h"

#include <stdlib.h>
#include <string.h>

int init(t_game *game)
{
    SNAKE_SIZE = SNAKE_START_SIZE;
    APPLE_POS = -1;

    MAP = calloc(HEIGHT * WIDTH, sizeof(char));
    if (!MAP)
        return ALLOCATION_FAILURE;
    MAP = memset(MAP, ' ' , HEIGHT * WIDTH);

    SNAKE_BODY = calloc(WIDTH * HEIGHT, sizeof(int));
    if (!SNAKE_BODY)
    {
        free(MAP);
        return ALLOCATION_FAILURE;
    }

    set_direction(&game->direction, RIGHT);

    vector start;
    start.y = HEIGHT / 2;
    start.x = 0;
    int snake_body_index = 0;
    for (int i = SNAKE_SIZE; i > 0; i--)
    {
        MAP[coord_to_index(start, WIDTH)] = '#';
        SNAKE_BODY[snake_body_index] = coord_to_index(start, WIDTH);
        snake_body_index++;
        start.x++;
    }
    return OK;
}