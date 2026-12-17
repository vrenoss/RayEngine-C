#include <stdlib.h>
#include <math.h>
#include "mob.h"
#include "test.h"

t_mob *create_mob(double x, double y, double size, double speed, size_t h, size_t w, char *color, t_texture *texture)
{
    t_mob *mob = malloc(sizeof(t_mob));
	mob->x = x;
	mob->y = y;
	mob->dist = 0.01;
	mob->size = size;
	mob->speed = speed;
	mob->height = h;
	mob->width = w;
	mob->color = color;
	mob->texture = texture;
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
	static const int dx[4] = {1, 0, -1, 0};
	static const int dy[4] = {0, 1, 0, -1};

    i = 0;
    while (i < board->nb_mobs)
    {
        best = -1;
        min = distance_squared(
            board->mobs[i]->x,
            board->mobs[i]->y,
            board->player->x,
            board->player->y
        );
        d = 0;
        while (d < 4)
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

t_mob	*in_mob(double x, double y, t_mob *mob)
{
	if ((x >= mob->x) && (x <= mob->x + mob->width - 1) && (y >= mob->y) && (y <= mob->y + mob->height - 1))
		return (mob);
	return (NULL);
}