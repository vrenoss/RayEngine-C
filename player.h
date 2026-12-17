#ifndef PLAYER_H
# define PLAYER_H

#include <stddef.h>

typedef struct s_player
{
    double  x;
    double  y;
    double  angle;
    double  speed;
    double  rot_speed;
    size_t  width;
    size_t  height;
}   t_player;

t_player	*create_player(double y, double x, size_t h, size_t w, double speed);

# endif