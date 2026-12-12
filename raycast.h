#ifndef RAYCAST_H
# define RAYCAST_H

#include <stddef.h>

typedef struct s_ray
{
	double	dist;
	size_t	charset_size;
	char	*charset;
}	t_ray;

# endif