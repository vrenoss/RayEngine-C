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

	// Bordures extérieures
	add_obj(board, create_obj(0, 0, 150, 5, 'X'));
	add_obj(board, create_obj(0, 145, 150, 5, 'X'));
	add_obj(board, create_obj(0, 0, 5, 150, 'X'));
	add_obj(board, create_obj(145, 0, 5, 150, 'X'));

	// Grande pièce en haut à gauche
	add_obj(board, create_obj(15, 15, 45, 5, 'X'));
	add_obj(board, create_obj(15, 15, 5, 35, 'X'));
	add_obj(board, create_obj(55, 15, 5, 25, 'X'));
	add_obj(board, create_obj(15, 45, 25, 5, 'X'));

	// Couloir horizontal supérieur
	add_obj(board, create_obj(75, 15, 55, 5, 'X'));
	add_obj(board, create_obj(75, 15, 5, 35, 'X'));
	add_obj(board, create_obj(125, 15, 5, 35, 'X'));

	// Obstacles isolés
	add_obj(board, create_obj(75, 35, 15, 5, 'X'));
	add_obj(board, create_obj(105, 35, 5, 15, 'X'));
	add_obj(board, create_obj(120, 55, 15, 5, 'X'));

	// Zone centrale : labyrinthe
	add_obj(board, create_obj(15, 65, 50, 5, 'X'));
	add_obj(board, create_obj(15, 65, 5, 35, 'X'));
	add_obj(board, create_obj(35, 85, 5, 30, 'X'));
	add_obj(board, create_obj(55, 65, 5, 35, 'X'));
	add_obj(board, create_obj(15, 110, 45, 5, 'X'));

	// Murs centraux
	add_obj(board, create_obj(75, 65, 5, 45, 'X'));
	add_obj(board, create_obj(95, 55, 5, 40, 'X'));
	add_obj(board, create_obj(115, 70, 5, 45, 'X'));
	add_obj(board, create_obj(75, 105, 45, 5, 'X'));

	// Partie basse gauche
	add_obj(board, create_obj(15, 125, 25, 5, 'X'));
	add_obj(board, create_obj(50, 125, 5, 15, 'X'));
	add_obj(board, create_obj(65, 125, 35, 5, 'X'));

	// Partie basse droite
	add_obj(board, create_obj(85, 125, 5, 15, 'X'));
	add_obj(board, create_obj(105, 125, 30, 5, 'X'));
	add_obj(board, create_obj(130, 95, 5, 35, 'X'));

	// Obstacles de différentes tailles
	add_obj(board, create_obj(20, 25, 8, 8, 'D'));
	add_obj(board, create_obj(40, 35, 5, 5, 'D'));
	add_obj(board, create_obj(85, 25, 10, 10, 'D'));
	add_obj(board, create_obj(115, 25, 5, 12, 'D'));

	add_obj(board, create_obj(25, 75, 8, 15, 'D'));
	add_obj(board, create_obj(45, 95, 8, 8, 'D'));
	add_obj(board, create_obj(85, 75, 5, 15, 'D'));
	add_obj(board, create_obj(105, 85, 8, 8, 'D'));

	add_obj(board, create_obj(20, 125, 8, 8, 'D'));
	add_obj(board, create_obj(65, 115, 10, 5, 'D'));
	add_obj(board, create_obj(10, 10, 2, 2, 'D'));
	add_obj(board, create_obj(95, 125, 5, 10, 'D'));
	add_obj(board, create_obj(120, 115, 8, 8, 'D'));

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
		display_raycast(board, 600, 80);
		frame_limit(start);
	}
	return (0);
}