#ifndef RAYCAST_H
# define RAYCAST_H

#include <stddef.h>

typedef struct s_texture
{
    char    ***texture;
    int     x;
    int     y;
}   t_texture;

typedef struct s_ray
{
    double  dist;
    double  x;
    double  y;
    size_t  charset_size;
    char    *charset;
    char    *color;
    t_texture   *texture;
}   t_ray;

# endif