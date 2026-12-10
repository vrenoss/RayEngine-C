#ifndef TEST_H
# define TEST_H

#include <stddef.h>

typedef struct s_obj
{
	size_t	x;
	size_t	y;
	size_t	height;
	size_t	width;
}	t_obj;

typedef struct s_player
{
	size_t	x;
	size_t	y;
	size_t	height;
	size_t	width;
}	t_player;

typedef struct s_board
{
	size_t		height;
	size_t		width;
	char		**board;
	t_obj		**objs;
	size_t		nb_objs;
	t_player	*player;
}	t_board;

t_obj	*create_obj(size_t y, size_t x, size_t h, size_t w);
int		in_obj(size_t x, size_t y, t_obj *obj);
void	add_obj(t_board *board, t_obj *obj);

void		update_board(t_board *board);
void		dislay_board(t_board *board);
void		clear_board();
t_board 	*create_board(size_t h, size_t w);

t_player 	*create_player(size_t y, size_t x, size_t h, size_t w);
void		player_movement(t_board *board, int key);

int	get_key(void);

# endif