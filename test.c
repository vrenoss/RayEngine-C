#include "test.h"
#include "texture.h"
#include "obj.h"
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
	
	t_texture *t1 = load_texture("textures/test2.tt");
	t_texture *t2 = load_texture("textures/test.tt");
 
    if (!board)
        return (1);
 
    // Bordures
    add_obj(board, create_obj(0, 0, 50, 1, 'X', "\033[38;2;201;185;088m", t1));
    add_obj(board, create_obj(0, 49, 25, 1, 'X', "\033[38;2;201;185;088m", t1));
	add_obj(board, create_obj(25, 49, 25, 1, 'X', "\033[38;2;201;185;088m", t2));
	add_obj(board, create_obj(25, 25, 1, 1, 'X', "\033[38;2;201;185;088m", t2));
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
		display_raycast(board, 500, 150, 80);
		frame_limit(start);
	}
	free_texture(t1);
	return (0);
}	