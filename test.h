#ifndef TEST_H
# define TEST_H

#include <stddef.h>
#include <math.h>
#include "raycast.h"
#include "obj.h"
#include "mob.h"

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
    t_mob		**mobs;
	size_t		nb_objs;
    size_t		nb_mobs;
	t_player	*player;
}	t_board;

void		update_board(t_board *board);
void		dislay_board(t_board *board);
void		clear_board();
void		add_obj(t_board *board, t_obj *obj);
void	    add_mob(t_board *board, t_mob *mob);
t_board 	*create_board(size_t h, size_t w);

t_player	*create_player(double y, double x, size_t h, size_t w, double speed);
void		player_movement(t_board *board, int key, double dt);
void		player_rotate(t_board *board, double angle);

t_ray	*raycast(t_board *board, double angle);
void    display_raycast(t_board *board, size_t nb_ray, size_t screen_h , double fov);

int		get_key(void);


#define DEG_TO_RAD (M_PI / 180.0)
#define MAX_DIST 150
#define SCREEN_SIZE 10
#define MAX_OBJ 150
#define MAX_MOB 15
#define MAX_STEP 0.5

# endif