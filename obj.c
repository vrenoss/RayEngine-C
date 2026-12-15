#include "test.h"
#include <stdlib.h>

t_obj  *create_obj(size_t y, size_t x, size_t h, size_t w, char c, char *color, t_texture *texture)
{
	t_obj *obj = malloc(sizeof(t_obj));
	
	if (!obj)
		return(NULL);
	obj->x = x;
	obj->y = y;
	obj->height = h;
	obj->width = w;
	obj->c = c;
	obj->color = color;
	obj->texture = texture;
	return (obj);
}


inline t_obj	*in_obj(size_t x, size_t y, t_obj *obj)
{
	if ((x >= obj->x) && (x <= obj->x + obj->width - 1) && (y >= obj->y) && (y <= obj->y + obj->height - 1))
		return (obj);
	return (NULL);
}

void	add_obj(t_board *board, t_obj *obj)
{
	if (!obj || board->nb_objs >= MAX_OBJ)
		return ;
	board->objs[board->nb_objs] = obj;
	board->nb_objs++;
}