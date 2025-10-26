#include "snake.h"

int coord_to_index(vector v, int w)
{
    return v.y * w + v.x;
}

void index_to_coord(int index, int w, vector *v)
{
    v->y = index / w;
    v->x = index % w;
}