#ifndef TEST_H
# define TEST_H

#include <stddef.h>
#include "raycast.h"
#include <math.h>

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

typedef struct s_board
{
	size_t		height;
	size_t		width;
	char		**board;
	t_obj		**objs;
	size_t		nb_objs;
	t_player	*player;
}	t_board;

t_obj  *create_obj(size_t y, size_t x, size_t h, size_t w, char c, char *color, t_texture *texture);
t_obj	*in_obj(size_t x, size_t y, t_obj *obj);
void	add_obj(t_board *board, t_obj *obj);

void		update_board(t_board *board);
void		dislay_board(t_board *board);
void		clear_board();
t_board 	*create_board(size_t h, size_t w);

t_player	*create_player(double y, double x, size_t h, size_t w, double speed);
void		player_movement(t_board *board, int key);

t_ray	*raycast(t_board *board, double angle);
void    display_raycast(t_board *board, size_t nb_ray, size_t screen_h , double fov);

int	get_key(void);

#define DEG_TO_RAD (M_PI / 180.0)
#define MAX_DIST 50
#define SCREEN_SIZE 10
#define MAX_OBJ 150

# endif