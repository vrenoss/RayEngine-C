#include "test.h"
#include <stdlib.h>

t_player  *create_player(size_t y, size_t x, size_t h, size_t w)
{
	t_player *player = malloc(sizeof(t_player));
	
	if (!player)
		return(NULL);
	player->x = x;
	player->y = y;
	player->height = h;
	player->width = w;
	return (player);
}

void	move_player(t_board *board, size_t x, size_t y)
{
	size_t	i = 0;

	while (i < board->nb_objs)
	{
		if (in_obj(x, y, board->objs[i]))
			return ;
		i++;
	}
	board->player->x = x;
	board->player->y = y;
}

void player_movement(t_board *board, int key)
{
	if (key == 'w')
		move_player(board, board->player->x, board->player->y - 1);
	if (key == 's')
		move_player(board, board->player->x, board->player->y + 1);
	if (key == 'd')
		move_player(board, board->player->x + 1, board->player->y);
	if (key == 'a')
		move_player(board, board->player->x - 1, board->player->y);
}
