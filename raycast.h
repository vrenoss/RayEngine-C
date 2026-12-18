#ifndef RAYCAST_H
# define RAYCAST_H

#include <stddef.h>
#include "obj.h"
#include "mob.h"

typedef struct s_ray
{
    double  dist;
    double  x;
    double  y;
    size_t  charset_size;
    char    *charset;
	t_obj	*obj;
	t_mob	**mobs;
    size_t  nb_mobs;
}   t_ray;

void	add_mob_ray(t_ray *ray, t_mob *mob);
void	free_ray(t_ray *ray);

# endif