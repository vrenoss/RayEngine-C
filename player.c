#include "test.h"
#include "obj.h"
#include "mob.h"
#include "player.h"
#include <stdlib.h>

/**
 * @brief Create a player object
 * 
 * @param y y position of player
 * @param x x position of player
 * @param h height of player's hitbox
 * @param w width of player's hitbox
 * @param speed deplacement speed of player
 * 
 * @return Player object
 */
t_player *create_player(double y, double x, size_t h, size_t w, double speed)
{
    t_player *player = malloc(sizeof(t_player));

    if (!player)
        return (NULL);
    player->x = x;
    player->y = y;
    player->height = h;
    player->width = w;
    player->speed = speed;
    player->rot_speed = 0.05;
    player->angle = 0;
    return (player);
}

static int can_move(t_board *board, double x, double y)
{
    size_t  i;
    size_t  px;
    size_t  py;
    int     cx;
    int     cy;

    if (x < 0 || y < 0
        || x + board->player->width > board->width
        || y + board->player->height > board->height)
        return (0);
    py = 0;
    while (py < board->player->height)
    {
        px = 0;
        while (px < board->player->width)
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

void move_player(t_board *board, double dx, double dy, double dt)
{
    t_player    *p = board->player;
    double      mx = dx * dt;
    double      my = dy * dt;
    double      dist;
    int         steps;
    int         i;

    dist = fmax(fabs(mx), fabs(my));
    steps = (int)ceil(dist / MAX_STEP);
    if (steps < 1)
        steps = 1;
    mx /= steps;
    my /= steps;
    i = 0;
    while (i < steps)
    {
        if (can_move(board, p->x + mx, p->y))
            p->x += mx;
        if (can_move(board, p->x, p->y + my))
            p->y += my;
        i++;
    }
}

void    player_rotate(t_board *board, double angle)
{
    board->player->angle += angle;
}

void player_movement(t_board *board, int key, double dt)
{
    t_player *p = board->player;

    if (key == 'a')
        move_player(board, cos(p->angle + 90 * DEG_TO_RAD) * p->speed, sin(p->angle + 90 * DEG_TO_RAD) * p->speed, -dt);
    if (key == 'd')
        move_player(board, cos(p->angle + 90 * DEG_TO_RAD) * p->speed, sin(p->angle + 90 * DEG_TO_RAD) * p->speed, dt);
    if (key == 'w')
        move_player(board, cos(p->angle) * p->speed, sin(p->angle) * p->speed, dt);
    if (key == '"')
        move_player(board, cos(p->angle) * p->speed * 2, sin(p->angle) * p->speed * 2, dt);
    if (key == 's')
        move_player(board, -cos(p->angle) * p->speed, -sin(p->angle) * p->speed, dt);
}

void shoot(t_board *board)
{
    t_ray *ray = raycast(board, 0);

    if (!ray)
        return ;
    if (ray->nb_mobs > 0)
        del_mob(board->mobs, &board->nb_mobs, ray->mobs[0]->id);
    free_ray(ray);
}