#include "test.h"
#include "frame_limiter.h"
#include <unistd.h>
#include <stdio.h>

int main(void)
{
    int key;
    int border = 5;
    struct timespec start;
	t_board *board = create_board(150, 150);

	if (!board)
		return (1);

	add_obj(board, create_obj(0, 0, 150, border, 'X'));
	add_obj(board, create_obj(0, 145, 150, border, 'X'));
	add_obj(board, create_obj(0, 0, border, 150, 'X'));
	add_obj(board, create_obj(145, 0, border, 150, 'X'));

	add_obj(board, create_obj(5, 25, 115, 5, 'X'));
	add_obj(board, create_obj(30, 50, 115, 5, 'X'));
	add_obj(board, create_obj(5, 75, 115, 5, 'X'));
	add_obj(board, create_obj(30, 100, 115, 5, 'X'));
	add_obj(board, create_obj(5, 125, 115, 5, 'X'));

	add_obj(board, create_obj(90, 5, 5, 12, 'X'));
	add_obj(board, create_obj(50, 30, 5, 12, 'X'));
	add_obj(board, create_obj(100, 38, 5, 12, 'X'));
	add_obj(board, create_obj(60, 63, 5, 12, 'X'));
	add_obj(board, create_obj(110, 55, 5, 12, 'X'));
	add_obj(board, create_obj(45, 88, 5, 12, 'X'));
	add_obj(board, create_obj(95, 80, 5, 12, 'X'));
	add_obj(board, create_obj(70, 113, 5, 12, 'X'));
	add_obj(board, create_obj(40, 130, 5, 10, 'X'));

	add_obj(board, create_obj(30, 10, 10, 10, 'D'));
	add_obj(board, create_obj(110, 33, 10, 10, 'D'));
	add_obj(board, create_obj(15, 58, 10, 10, 'D'));
	add_obj(board, create_obj(80, 83, 10, 10, 'D'));
	add_obj(board, create_obj(120, 108, 10, 10, 'D'));
	add_obj(board, create_obj(100, 133, 10, 10, 'D'));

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
		display_raycast(board, 200, 100);
		frame_limit(start);
	}
	return (0);
}