#include "test.h"
#include "frame_limiter.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
 
int main(void)
{
    int key;
    int border = 5;
    struct timespec start;
    t_board *board = create_board(50, 50);
	
	t_texture *t1 = malloc(sizeof(t_texture));

	t1->texture = malloc(4 * sizeof(char **));

	t1->texture[0] = malloc(4 * sizeof(char *));
	t1->texture[1] = malloc(4 * sizeof(char *));
	t1->texture[2] = malloc(4 * sizeof(char *));
	t1->texture[3] = malloc(4 * sizeof(char *));

	// Ligne 0
	t1->texture[0][0] = "\033[38;2;201;185;088m";
	t1->texture[0][1] = "\033[38;2;190;000;078m";
	t1->texture[0][2] = "\033[38;2;201;185;088m";
	t1->texture[0][3] = "\033[38;2;212;197;104m";

	// Ligne 1
	t1->texture[1][0] = "\033[38;2;190;000;078m";
	t1->texture[1][1] = "\033[38;2;201;185;088m";
	t1->texture[1][2] = "\033[38;2;212;197;104m";
	t1->texture[1][3] = "\033[38;2;201;185;088m";

	// Ligne 2
	t1->texture[2][0] = "\033[38;2;201;185;088m";
	t1->texture[2][1] = "\033[38;2;212;197;104m";
	t1->texture[2][2] = "\033[38;2;201;185;088m";
	t1->texture[2][3] = "\033[38;2;190;000;078m";

	// Ligne 3
	t1->texture[3][0] = "\033[38;2;212;197;104m";
	t1->texture[3][1] = "\033[38;2;201;185;088m";
	t1->texture[3][2] = "\033[38;2;190;000;078m";
	t1->texture[3][3] = "\033[38;2;201;185;088m";

	t1->x = 4;
	t1->y = 4;
 
    if (!board)
        return (1);
 
    // Bordures
    add_obj(board, create_obj(0, 0, 50, 1, 'X', "\033[38;2;201;185;088m", t1));
    add_obj(board, create_obj(0, 49, 50, 1, 'X', "\033[38;2;201;185;088m", t1));
    add_obj(board, create_obj(0, 1, 1, 48, 'X', "\033[38;2;201;185;088m", t1));
    add_obj(board, create_obj(49, 1, 1, 48, 'X', "\033[38;2;201;185;088m", t1));

	while(1)
	{
		clock_gettime(CLOCK_MONOTONIC, &start);
		key = get_key();
		if (key == 'q')
			break ;
		player_movement(board, key);
		clear_board();
		update_board(board);
		//dislay_board(board);
		display_raycast(board, 500, 120, 80);
		frame_limit(start);
	}
	return (0);
}