#ifndef MOB_H
# define MOB_H

#include "texture.h"
#include "player.h"

typedef struct s_mob
{
	double	x;
	double	y;
	double	dist;
	double	size;
	double	speed;
	size_t	height;
	size_t	width;
	char	*color;
	char    *type;
	size_t	id;
	t_texture *texture;
}	t_mob;

t_mob	*create_mob(double x, double y, double size, double speed, size_t h, size_t w, char *color, t_texture *texture, char *type);
t_mob	*in_mob(double x, double y, t_mob *mob);
void	del_mob(t_mob **tab, size_t *n, size_t id);

# endif