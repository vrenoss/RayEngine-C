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

void follow(t_mob *mob, t_player *player, double dt)
{
    double dx = player->x - mob->x;
    double dy = player->y - mob->y;
    double d = hypot(dx, dy);

    if (d <= mob->speed)
        return;
    mob->x += dx / d * mob->speed * dt;
    mob->y += dy / d * mob->speed * dt;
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