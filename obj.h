#ifndef OBJ_H
# define OBJ_H

#include <stddef.h>
#include "raycast.h"
#include "texture.h"

typedef struct s_obj
{
	size_t	x;
	size_t	y;
	size_t	height;
	size_t	width;
	char	c;
	char	*color;
	t_texture *texture;
}	t_obj;

t_obj  *create_obj(size_t y, size_t x, size_t h, size_t w, char c, char *color, t_texture *texture);
t_obj	*in_obj(size_t x, size_t y, t_obj *obj);

# endif