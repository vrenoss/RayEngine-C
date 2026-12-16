#ifndef MOB_H
# define MOB_H

#include "texture.h"

typedef struct s_mob
{
	double	x;
	double	y;
	size_t	height;
	size_t	width;
	char	*color;
	t_texture *texture;
}	t_mob;

t_mob   *create_mob(double x, double y, size_t h, size_t w, char *color, t_texture *texture);
t_mob	*in_mob(double x, double y, t_mob *mob);

# endif