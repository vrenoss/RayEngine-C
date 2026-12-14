#ifndef RAYCAST_H
# define RAYCAST_H

#include <stddef.h>
#include "obj.h"

typedef struct s_ray
{
    double  dist;
    double  x;
    double  y;
    size_t  charset_size;
    char    *charset;
	t_obj	*obj;
}   t_ray;

# endif