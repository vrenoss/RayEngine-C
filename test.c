#include "test.h"
#include "frame_limiter.h"
#include <unistd.h>
#include <stdio.h>

int main(void)
{
    int key;
    int border = 5;
    struct timespec start;
    t_board *board = create_board(300, 300);

    if (!board)
        return (1);

    add_obj(board, create_obj(0, 0, 300, border, 'X'));
    add_obj(board, create_obj(0, 295, 300, border, 'X'));
    add_obj(board, create_obj(0, 0, border, 300, 'X'));
    add_obj(board, create_obj(295, 0, border, 300, 'X'));

    add_obj(board, create_obj(40, 30, 5, 80, 'X'));
    add_obj(board, create_obj(40, 110, 70, 5, 'X'));
    add_obj(board, create_obj(105, 30, 5, 85, 'X'));

    add_obj(board, create_obj(150, 20, 5, 100, 'X'));
    add_obj(board, create_obj(150, 115, 80, 5, 'X'));
    add_obj(board, create_obj(225, 40, 5, 80, 'X'));

    add_obj(board, create_obj(30, 160, 80, 5, 'X'));
    add_obj(board, create_obj(105, 160, 5, 80, 'X'));

    add_obj(board, create_obj(140, 160, 5, 100, 'X'));
    add_obj(board, create_obj(140, 200, 80, 5, 'X'));

    add_obj(board, create_obj(240, 150, 5, 100, 'X'));
    add_obj(board, create_obj(190, 245, 55, 5, 'X'));

    add_obj(board, create_obj(65, 50, 15, 15, 'D'));
    add_obj(board, create_obj(175, 65, 20, 20, 'D'));
    add_obj(board, create_obj(55, 205, 20, 20, 'D'));
    add_obj(board, create_obj(180, 225, 15, 15, 'D'));
    add_obj(board, create_obj(260, 70, 15, 15, 'D'));
    add_obj(board, create_obj(260, 180, 15, 15, 'D'));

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
		display_raycast(board, 150, 80);
		frame_limit(start);
	}
	return (0);
}