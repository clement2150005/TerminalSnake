#ifndef SNAKE_H
#define SNAKE_H

#include <termios.h>

#define MAP        (game->map)
#define SNAKE_BODY (game->snake_body)
#define SNAKE_SIZE (game->snake_size)
#define APPLE_POS (game->apple_pos)

enum e_
{
    WIDTH = 20,
    HEIGHT = 20,
    SNAKE_START_SIZE = 5,
    GAME_SPEED = 7
}   e_settings;

enum e_return_values
{
    OK,
    ALLOCATION_FAILURE,
    GAME_OVER,
    WIN,
    QUIT
}   e_return_values;

typedef enum e_directions
{
    UP = 'w',
    DOWN = 's',
    LEFT = 'a',
    RIGHT = 'd'
}   e_directions;

typedef struct vector
{
    int    y;
    int    x;
}   vector;

typedef struct s_game
{
    int     h;
    int     w;
    char    *map;
    int     *snake_body;
    int     snake_size;
    int     apple_pos;
    vector  direction;
}   t_game;

int init(t_game *game);
void enable_raw_mode(struct termios *orig);
void disable_raw_mode(struct termios *orig);
int game_loop(t_game *game);
int coord_to_index(vector v, int w);
void index_to_coord(int index, int w, vector *v);
void set_direction(vector *v, e_directions d);
void print_frame(t_game *game);
void print_game_over(t_game *game);
void print_win(t_game *game);
int update_snake(vector direction, t_game *game);

#endif