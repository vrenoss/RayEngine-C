#include "test.h"
#include "obj.h"
#include <stdlib.h>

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

void move_player(t_board *board, double dx, double dy)
{
    t_player *p = board->player;

    if (can_move(board, p->x + dx, p->y))
        p->x += dx;
    if (can_move(board, p->x, p->y + dy))
        p->y += dy;
}

void player_movement(t_board *board, int key)
{
    t_player *p = board->player;

    if (key == 'a')
        p->angle -= p->rot_speed;
    if (key == 'd')
        p->angle += p->rot_speed;
    if (key == 'w')
        move_player(board, cos(p->angle) * p->speed, sin(p->angle) * p->speed);
    if (key == 's')
        move_player(board, -cos(p->angle) * p->speed, -sin(p->angle) * p->speed);
}
