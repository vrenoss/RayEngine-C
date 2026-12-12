#include "test.h"
#include "raycast.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

t_ray *setup_default(void)
{
    t_ray *ray = malloc(sizeof(t_ray));

    if (!ray)
        return (NULL);
    ray->dist = 0;
    ray->charset = "@%#*+=-:. ";
    ray->charset_size = strlen(ray->charset);
    return (ray);
}

t_ray *raycast(t_board *board, double angle)
{
    double  max_dist = MAX_DIST;
    t_ray   *ray;
    double  step = 0.1;
	double  x = board->player->x + board->player->width / 2.0;
	double  y = board->player->y + board->player->height / 2.0;
    size_t  i;
    ray = setup_default();

    while (ray->dist < max_dist)
    {
        x += cos(board->player->angle + angle) * step;
        y += sin(board->player->angle + angle) * step;
        ray->dist += step;
        if (x < 0 || y < 0 || x >= board->width || y >= board->height)
            return (ray);
        i = 0;
        while (i < board->nb_objs)
        {
            if (in_obj((int)x, (int)y, board->objs[i]))
                return (ray);
            i++;
        }
    }
    ray->dist = MAX_DIST;
    return (ray);
}

void    display_raycast(t_board *board, size_t nb_ray, double fov)
{
    size_t  i = 0;
    double  angle = -fov / 2;
    double  ray_angle;
    size_t  y;
    double  half;
    size_t  screen_size = MAX_DIST;
    size_t  row_len = nb_ray + 1;
    size_t  total = row_len * screen_size;
    t_ray   *ray;
    char    *buf;
    char    c;

    buf = malloc(total);
    if (!buf)
        return ;
    y = 0;
    while (y < screen_size)
        buf[y++ * row_len + nb_ray] = '\n';

    while (i < nb_ray)
    {
        ray_angle = angle * DEG_TO_RAD;
        ray = raycast(board, ray_angle);
        ray->dist = ray->dist * cos(ray_angle);
        half = (screen_size / ray->dist * SCREEN_SIZE) / 2;
        if (half < 0)
            half = 0;
        c = ray->charset[(int)(ray->dist / MAX_DIST * (ray->charset_size))];    
        y = screen_size / 2;
        while (y > 0)
        {
            y--;
            if ((screen_size / 2 - y) <= half)
                buf[y * row_len + i] = c;
            else
                buf[y * row_len + i] = ' ';
        }
        y = screen_size / 2;
        while (y < screen_size)
        {
            if ((y - screen_size / 2 + 1) <= half)
                buf[y * row_len + i] = c;
            else
                buf[y * row_len + i] = '_';
            y++;
        }
        angle += fov / nb_ray;
        free(ray);
        i++;
    }
    write(1, buf, total);
    free(buf);
}