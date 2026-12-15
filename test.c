#include "test.h"
#include "texture.h"
#include "obj.h"
#include "frame_limiter.h"
#include "input.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
 
int main(void)
{
    int key;
	t_input	in;
    int border = 5;
	double dt;
    struct timespec start;
    t_board *board = create_board(200, 200);
	if (!init_input(&in))
		return (1);
	t_texture *t1 = load_texture("textures/test3.tt");
	t_texture *t2 = load_texture("textures/test.tt");
	t_texture *t3 = load_texture("textures/torpi.tt");
	t_texture *t4 = load_texture("textures/chef.tt");
 
    if (!board)
        return (1);
 
    add_obj(board, create_obj(0, 0, 50, 1, 'X', "\033[38;2;201;185;088m", t1));
    add_obj(board, create_obj(0, 49, 20, 10, 'X', "\033[38;2;201;185;088m", t2));
	add_obj(board, create_obj(30, 49, 20, 10, 'X', "\033[38;2;201;185;088m", t3));
	add_obj(board, create_obj(25, 25, 1, 1, 'X', "\033[38;2;201;185;088m", t2));
    add_obj(board, create_obj(0, 1, 1, 48, 'X', "\033[38;2;201;185;088m", t1));
    add_obj(board, create_obj(49, 1, 1, 48, 'X', "\033[38;2;201;185;088m", t1));
	while(1)
	{
		dt = get_delta_time();
		clock_gettime(CLOCK_MONOTONIC, &start);
		update_input(&in);
		if (is_key_down(&in, XK_Escape))
			break ;
		if (is_key_down(&in, XK_w))
		{
			player_movement(board, 'w', dt);
		}
		if (is_key_down(&in, XK_s))
		{
			player_movement(board, 's', dt);
		}
		if (is_key_down(&in, XK_a))
		{
			player_movement(board, 'a', dt);
		}
		if (is_key_down(&in, XK_d))
		{
			player_movement(board, 'd', dt);
		}
		clear_board();
		//update_board(board);
		//dislay_board(board);
		size_t lena = display_raycast(board, 600, 150, 70);
		printf("\n%zu", lena); 
		printf("\n%f", dt);
		frame_limit(start);
	}
	close_input(&in);
	free_texture(t1);
	return (0);
}	