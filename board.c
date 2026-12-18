/**
 * @file board.c manage the creation of the board
 */

#include "player.h"
#include "test.h"
#include "obj.h"
#include "mob.h"
#include <stdlib.h>
#include <unistd.h>

/**
 * @brief Create a board object
 * 
 * @param h height of the board
 * @param w width of the board
 * 
 * @return Board object
 * @warning The board must be freed at the end of the program. Eg: with free_board()
 */
t_board  *create_board(size_t h, size_t w)
{
	size_t	i = 0;
	t_board *board = malloc(sizeof(t_board));
	
	if (!board)
		return(NULL);
	
	board->height = h;
	board->width = w;
	board->nb_objs = 0;
	board->nb_mobs = 0;
	board->player = create_player(29, 29, 3 ,3, 0.2);
	board->board = calloc(h, sizeof(char *));
	if (!board->board)
		return (NULL);
	while (i < h)
	{
		board->board[i] = calloc(w, sizeof(char));
		if (!board->board[i])
		{
			while (i)
			{
				i--;
				free(board->board[i]);
			}
			free(board->board);
			return (NULL);
		}
		i++;
	}
	board->objs = calloc(MAX_OBJ, sizeof(t_obj *));
	board->mobs = calloc(MAX_MOB, sizeof(t_mob *));
	return (board);
}

void dislay_board(t_board *board)
{
	char	*screen = calloc((board->width + 1) * board->height + 1, sizeof(char));
	size_t	i = 0;
	size_t	x = 0;
	size_t	y = 0;
	
	if (!screen)
		return ;
	while(y < board->height)
	{
		x = 0;
		while(x < board->width)
		{
			screen[i] = board->board[x][y];
			x++;
			i++;
		}
		screen[i] = '\n';
		i++;
		y++;
	}
	write(1, screen, (board->width + 1) * board->height);
}

void	update_board(t_board *board)
{
	char	empty = ' ';
	char	char_player = 'o';
	size_t	x = 0;
	size_t	y = 0;
	size_t	i;

	while(y < board->height)
	{
		x = 0;
		while(x < board->width)
		{
			i = 0;
			while(i < board->nb_objs)
			{
				if (in_obj(x, y, board->objs[i]))
				{
					board->board[x][y] = board->objs[i]->c;
					break;
				}
				else
					board->board[x][y] = empty;	
				i++;
			}
			x++;
		}
		y++;
	}
	y = 0;
	while(y < board->player->height)
	{
		x = 0;
		while(x < board->player->width)
		{
			board->board[(int)x + (int)board->player->x][(int)y + (int)board->player->y] = char_player;
			x++;
		}
		y++;
	}
}

void    clear_board(void)
{
    write(1, "\033[H\033[3J", 7);
}

void    free_board(t_board *board)
{
    size_t  i;

    if (!board)
        return ;
    i = 0;
    while (board->board && i < board->height)
        free(board->board[i++]);
    free(board->board);
    i = 0;
    while (board->objs && i < board->nb_objs)
        free(board->objs[i++]);
    free(board->objs);
    i = 0;
    while (board->mobs && i < board->nb_mobs)
        free(board->mobs[i++]);
    free(board->mobs);
    free(board->player);
    free(board);
}