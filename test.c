#include "test.h"
#include "frame_limiter.h"
#include <unistd.h>
#include <stdio.h>

int	main()
{
	int	key;
	struct timespec start;
	t_board *board = create_board(20, 20);

	add_obj (board, create_obj(0, 0, board->width, 2));
	add_obj (board, create_obj(5, 5, 10, 10));
	add_obj (board, create_obj(0, board->width - 2, 0, 2));
	add_obj (board, create_obj(17, 7, 2, 2));
	while(1)
	{
		clock_gettime(CLOCK_MONOTONIC, &start);
		key = get_key();
		if (key == 'q')
			break ;
		player_movement(board, key);
		clear_board();
		update_board(board);
		dislay_board(board);
		frame_limit(start);
	}
	return (0);
}