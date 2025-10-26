#include "snake.h"

#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>

int generate_apple(t_game *game)
{
	int *free_cells;
	int free_count = 0;

	free_cells = calloc(WIDTH * HEIGHT - SNAKE_SIZE, sizeof(int));
	if (!free_cells)
		return ALLOCATION_FAILURE;

	for (int i = 0; i < WIDTH * HEIGHT; i++)
	{
		if (MAP[i] != '#')
		{
			free_cells[free_count] = i;
			free_count++;
		}
	}

	if (free_count == 0)
	{
		free(free_cells);
		return WIN;
	}

	APPLE_POS = free_cells[arc4random_uniform(free_count)];

    MAP[APPLE_POS] = '$';
	free(free_cells);
	return OK;
}


int get_key_strokes(vector *dir)
{
	int ret = OK;

	int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
	fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);

	char c;
	ssize_t n = read(STDIN_FILENO, &c, 1);
	if (n > 0 && (c == UP || c == DOWN || c == LEFT || c == RIGHT))
	{
		set_direction(dir, (e_directions)c);
		ret = OK;
	}
	else if (n > 0 && (c == 27))
		ret = QUIT;

	tcflush(STDIN_FILENO, TCIFLUSH);
	fcntl(STDIN_FILENO, F_SETFL, flags);
    return ret;
}

int game_loop(t_game *game)
{
    int ret = OK;
    while (1)
    {
        ret = get_key_strokes(&game->direction);
        if (ret == QUIT)
            break;

        if (APPLE_POS == -1)
        {
            ret = generate_apple(game);
            if (ret == ALLOCATION_FAILURE)
            {
                free(SNAKE_BODY);
                free(MAP);
                return ALLOCATION_FAILURE;
            }
            if (ret == WIN)
                break;
        }
        print_frame(game);
        usleep(1000000 / GAME_SPEED);
        ret = update_snake(game->direction, game);
        if (ret == GAME_OVER)
            break;
    }
    return ret;
}