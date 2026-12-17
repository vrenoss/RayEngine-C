#include "test.h"
#include "texture.h"
#include "obj.h"
#include "frame_limiter.h"
#include "input.h"
#include "fov.h"
#include "player.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
 
int main(void)
{
	t_input	in;
	double 	dt;
    struct	timespec start;
	t_fov *fov = create_fov();

    t_board *board = create_board(200, 200);
	if (!init_input(&in))
		return (1);
	t_texture *t1 = load_texture("textures/test3.tt");
	t_texture *t2 = load_texture("textures/post.tt");
	t_texture *t5 = load_texture("textures/wall.tt");
	t_texture *t3 = load_texture("textures/wall.tt");
	t_texture *t4 = load_texture("textures/wall.tt");
 
    if (!board)
        return (1);
 
    add_obj(board, create_obj(0, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(7, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(14, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(21, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(28, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(35, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(42, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(49, 0, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
    add_obj(board, create_obj(0, 49, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(7, 49, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(14, 49, 7, 7, 'X', "\033[38;2;201;185;088m", t4));
	add_obj(board, create_obj(30, 49, 20, 7, 'X', "\033[38;2;201;185;088m", t3));
	add_obj(board, create_obj(25, 25, 1, 1, 'X', "\033[38;2;201;185;088m", t2));
    add_obj(board, create_obj(49, 1, 1, 48, 'X', "\033[38;2;201;185;088m", t1));

	add_mob(board, create_mob(15, 15, 0.7, 0.1, 3, 3, "\033[38;2;201;185;088m", t5));
	add_mob(board, create_mob(26, 100, 0.7, 0.12, 3, 3, "\033[38;2;201;185;088m", t5));
	add_mob(board, create_mob(57, 67, 0.7, 0.17, 3, 3, "\033[38;2;201;185;088m", t5));
	while(1)
	{
		dt = get_delta_time();
		clock_gettime(CLOCK_MONOTONIC, &start);
		update_input(&in);
		if (is_key_down(&in, XK_q))
			break ;
		if (is_key_down(&in, XK_w) && (is_key_down(&in, XK_Shift_L)))
		{
			sprint_fov(fov);
			player_movement(board, '"', dt);
		}
		else if (is_key_down(&in, XK_w))
		{
			normal_fov(fov);
			player_movement(board, 'w', dt);
		}
		else
			normal_fov(fov);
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
		if (in.mouse_dx != 0)
			player_rotate(board, in.mouse_dx * SENSITIVITY);
		clear_board();
		follow(board->mobs[0], board->player, dt);
		follow(board->mobs[1], board->player, dt);
		follow(board->mobs[2], board->player, dt);
		update_board(board);
		//dislay_board(board);
		display_raycast(board, 600, 150, fov->fov);
		printf("\n%f", dt);
		frame_limit(start);
	}
	close_input(&in);
	free_texture(t1);
	free_texture(t2);
	free_texture(t3);
	free_texture(t4);
	free_board(board);
	free(fov);
	return (0);
}	