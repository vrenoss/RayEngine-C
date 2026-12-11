#include "test.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

double raycast(t_board *board, double angle)
{
    double  max_dist = MAX_DIST;
    double  dist = 0;
    double  step = 0.05;
	double x = board->player->x + board->player->width / 2.0;
	double y = board->player->y + board->player->height / 2.0;
    size_t  i;

    while (dist < max_dist)
    {
        x += cos(board->player->angle + angle) * step;
        y += sin(board->player->angle + angle) * step;
        dist += step;
        if (x < 0 || y < 0 || x >= board->width || y >= board->height)
            return (dist);
        i = 0;
        while (i < board->nb_objs)
        {
            if (in_obj((int)x, (int)y, board->objs[i]))
                return (sqrtf((x - board->player->x) * (x - board->player->x) + (y - board->player->y) * (y - board->player->y)));
            i++;
        }
    }
    return (max_dist);
}

void    display_raycast(t_board *board, size_t nb_ray, double fov)
{
    size_t  i = 0;
    double  angle = -fov / 2;
    double  ray_angle;
    char    **screen;
    size_t  y;
    double  dist;
    double  half;
    size_t  screen_size = MAX_DIST;

    screen = calloc(nb_ray, sizeof(char *));
    if (!screen)
        return ;
    while(i < nb_ray)
    {
        ray_angle = angle * DEG_TO_RAD;
        dist = raycast(board, ray_angle);
        half = (screen_size - dist) / 2;
        if (half < 0)
            half = 0;
        screen[i] = calloc(screen_size, sizeof(char));
        y = screen_size / 2;
        while (y > 0)
        {
            y--;
            if ((screen_size / 2 - y) <= half)
                screen[i][y] = '#';
            else
                screen[i][y] = ' ';
        }
        y = screen_size / 2;
        while (y < screen_size)
        {
            if ((y - screen_size / 2 + 1) <= half)
                screen[i][y] = '#';
            else
                screen[i][y] = '"';
            y++;
        }
        angle += fov / nb_ray;
        i++;
    }
    y = 0;
    while (y < screen_size)
    {
        i = 0;
        while (i < nb_ray)
        {
            write(1, &screen[i][y], 1);
            i++;
        }
        write(1, "\n", 1);
        y++;
    }
    i = 0;
    while (i < nb_ray)
        free(screen[i++]);
    free(screen);
}