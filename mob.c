#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "mob.h"
#include "test.h"

t_mob *create_mob(double x, double y, double size, double speed, size_t h, size_t w, char *color, t_texture *texture, char *type)
{
	static size_t id = 0;
	id++;
    t_mob *mob = malloc(sizeof(t_mob));
	mob->x = x;
	mob->y = y;
	mob->dist = 0.01;
	mob->size = size;
	mob->id = id;
	mob->speed = speed;
	mob->height = h;
	mob->width = w;
	mob->color = color;
	mob->texture = texture;
	mob->type = type;
    return (mob);
}

static int can_move_mob(t_board *board, t_mob *mob,double x,double y)
{
    size_t  i;
    size_t  px;
    size_t  py;
    int     cx;
    int     cy;

    if (x < 0 || y < 0
        || x + mob->width > board->width
        || y + mob->height > board->height)
        return (0);
    py = 0;
    while (py < mob->height)
    {
        px = 0;
        while (px < mob->width)
        {
            cx = (int)x + px;
            cy = (int)y + py;
            i = 0;
            while (i < board->nb_objs)
            {
                if (in_obj(cx, cy, board->objs[i]))
                    return (0);
                i++;
            }
            px++;
        }
        py++;
    }
    return (1);
}

static double distance_squared(double x1, double y1, double x2, double y2)
{
    double dx = x1 - x2;
    double dy = y1 - y2;

    return (dx * dx + dy * dy);
}

void follow(t_board *board, double dt)
{
    int i;
    int d;
    int best;
    double min;
    double nx;
    double ny;
    double dist;
    double speed;
	static const int dx[8] = {1, 0, -1, 0, 1, -1, 1, -1};
	static const int dy[8] = {0, 1, 0, -1, 1, 1, -1, -1};

    i = 0;
    while (i < board->nb_mobs)
    {
		if (strcmp("enemy", board->mobs[i]->type) == 0)
		{
			best = -1;
			min = distance_squared(
				board->mobs[i]->x,
				board->mobs[i]->y,
				board->player->x,
				board->player->y
			);
			d = 0;
			while (d < 8)
			{
				speed = board->mobs[i]->speed * dt;
				nx = board->mobs[i]->x + dx[d] * speed;
				ny = board->mobs[i]->y + dy[d] * speed;

				if (can_move_mob(board, board->mobs[i], nx, ny))
				{
					dist = distance_squared(
						nx, ny,
						board->player->x,
						board->player->y
					);

					if (dist < min)
					{
						min = dist;
						best = d;
					}
				}
				d++;
			}
			if (best != -1)
			{
				board->mobs[i]->x += dx[best] * speed;
				board->mobs[i]->y += dy[best] * speed;
			}
			i++;
		}
    }
}


void	add_mob(t_board *board, t_mob *mob)
{
	if (!mob || board->nb_mobs >= MAX_MOB)
		return ;
	board->mobs[board->nb_mobs] = mob;
	board->nb_mobs++;
}

void	add_mob_ray(t_ray *ray, t_mob *mob)
{
	if (!mob || ray->nb_mobs >= MAX_MOB)
		return ;
	ray->mobs[ray->nb_mobs] = mob;
	ray->nb_mobs++;
}

void del_mob(t_mob **tab, size_t *n, size_t id)
{
    size_t i = 0;

    while (i < *n && tab[i]->id != id)
        i++;

    if (i < *n)
    {
        free(tab[i]);

        while (i < *n - 1)
        {
            tab[i] = tab[i + 1];
            i++;
        }
        (*n)--;
        tab[*n] = NULL;
    }
}

/**
 * @brief check if the pos (x ; y) is in mob's hitbox
 * 
 * @param x x pos checked
 * @param y y pos checked
 * @param mob checked mob collision
 * 
 * @retval mob if collision is true else NULL
 */
t_mob	*in_mob(double x, double y, t_mob *mob)
{
	if ((x >= mob->x) && (x <= mob->x + mob->width - 1) && (y >= mob->y) && (y <= mob->y + mob->height - 1))
		return (mob);
	return (NULL);
}