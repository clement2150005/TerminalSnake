#include "snake.h"

#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

void set_direction(vector *v, e_directions d)
{
	if (d == UP && v->y != 1)
	{
		v->y = -1;
		v->x = 0;
	}
	else if (d == DOWN && v->y != -1)
	{
		v->y = 1;
		v->x = 0;
	}
	else if (d == LEFT && v->x != 1)
	{
		v->y = 0;
		v->x = -1;
	}
	else if (d == RIGHT && v->x != -1)
	{
		v->y = 0;
		v->x = 1;
	}
}

int compute_new_head(vector direction, t_game *game, int *new_head_idx, int *grow)
{
	int head_idx = SNAKE_BODY[SNAKE_SIZE - 1];
	vector head;
	index_to_coord(head_idx, WIDTH, &head);

	vector new_head = head;
	new_head.x += direction.x;
	new_head.y += direction.y;

	if (new_head.x < 0 || new_head.x >= WIDTH || new_head.y < 0 || new_head.y >= HEIGHT)
		return GAME_OVER;

	*new_head_idx = coord_to_index(new_head, WIDTH);

	for (int i = 0; i < SNAKE_SIZE; i++)
		if (SNAKE_BODY[i] == *new_head_idx)
			return GAME_OVER;

	if (*new_head_idx == APPLE_POS)
	{
		*grow = 1;
		APPLE_POS = -1;
	}

	return OK;
}

void update_snake_body(int new_head_idx, int grow, t_game *game)
{
	if (!grow)
	{
		int old_tail = SNAKE_BODY[0];
		for (int i = 0; i < SNAKE_SIZE - 1; i++)
			SNAKE_BODY[i] = SNAKE_BODY[i + 1];
		MAP[old_tail] = ' ';
	}

	if (grow)
		SNAKE_BODY[SNAKE_SIZE] = new_head_idx;
	else
		SNAKE_BODY[SNAKE_SIZE - 1] = new_head_idx;

	MAP[new_head_idx] = '#';

	if (grow)
		SNAKE_SIZE++;
}

int update_snake(vector direction, t_game *game)
{
	int new_head_idx;
	int grow = 0;

	if (compute_new_head(direction, game, &new_head_idx, &grow) == GAME_OVER)
		return GAME_OVER;

	update_snake_body(new_head_idx, grow, game);
	return OK;
}

