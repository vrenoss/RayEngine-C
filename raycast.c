#include "test.h"
#include "obj.h"
#include "raycast.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

static t_ray *setup_default(void)
{
    t_ray *ray = malloc(sizeof(t_ray));

    if (!ray)
        return (NULL);
    ray->dist = 0;
    ray->charset = "@%#*+=-:. ";
    ray->charset_size = strlen(ray->charset);
    ray->obj = NULL;
    return (ray);
}

t_ray *raycast(t_board *board, double angle)
{
    double  max_dist = MAX_DIST;
    t_ray   *ray;
    double  step = 0.1;
    size_t  i;
    ray = setup_default();
	ray->x = board->player->x + board->player->width / 2.0;
	ray->y = board->player->y + board->player->height / 2.0;
    
    while (ray->dist < max_dist)
    {
        ray->x += cos(board->player->angle + angle) * step;
        ray->y += sin(board->player->angle + angle) * step;
        ray->dist += step;
        if (ray->x < 0 || ray->y < 0 || ray->x >= board->width || ray->y >= board->height)
            return (ray);
        i = 0;
        while (i < board->nb_objs)
        {
            if (in_obj((int)ray->x, (int)ray->y, board->objs[i]))
            {
                ray->obj = board->objs[i];
                return (ray);
            }
            i++;
        }
    }
    ray->dist = MAX_DIST;
    return (ray);
}

static int  texture_column(t_ray *ray, double angle)
{
    if (!in_obj((int)(ray->x - cos(angle) * 0.1), (int)ray->y, ray->obj))
        return ((int)((ray->y - ray->obj->y) / ray->obj->height * ray->obj->texture->x));
    return ((int)((ray->x - ray->obj->x) / ray->obj->width * ray->obj->texture->x));
}	

static int texture_row(size_t y, size_t screen_h, double half, size_t texture_h)
{
    double pos;

    if (half <= 0)
        return (0);
    pos = ((double)y - ((double)screen_h / 2.0) + half)
        / (2.0 * half);
    if (pos < 0)
        pos = 0;
    if (pos >= 1)
        pos = 0.999999;
    return ((int)(pos * texture_h));
}

void    display_raycast(t_board *board, size_t nb_ray, size_t screen_h , double fov)
{
    size_t  i = 0;
    double  angle = -fov / 2;
    double  ray_angle;
    size_t  y;
    double  half;
    size_t  screen_size = screen_h;
    size_t  row_len = nb_ray + 1;
    size_t  total = row_len * screen_size;
    t_ray   *ray;
    char    *buf;
    char    c;
    int     rgb_size = 20;
    char    rgb[20];

    buf = malloc(total * rgb_size);
    if (!buf)
        return ;
    y = 0;
    while (y < screen_size)
        memcpy(buf + (y++ * row_len + nb_ray) * rgb_size, "\033[38;2;255;255;255m\n", rgb_size);

    while (i < nb_ray)
    {
        ray_angle = angle * DEG_TO_RAD;
        ray = raycast(board, ray_angle);
        ray->dist = ray->dist * cos(ray_angle);
        half = (screen_size / ray->dist * SCREEN_SIZE) / 2;
        if (half < 0)
            half = 0;
        c = ray->charset[(int)(ray->dist / MAX_DIST * (ray->charset_size))];
        if (ray->obj && ray->obj->color)
            memcpy(rgb, ray->obj->color, rgb_size - 1);
        else
            memcpy(rgb, "\033[38;2;255;255;255m", rgb_size - 1);
        rgb[19] = c;
        y = screen_size / 2;
        while (y > 0)
        {
            y--;
            if (ray->obj && ray->obj->texture && half > 0 && (int)(ray->dist / MAX_DIST * 10) < TEXTURE_DIST)
                memcpy(rgb, ray->obj->texture->texture[texture_row(y, screen_size, half, ray->obj->texture->y)][texture_column(ray, board->player->angle + ray_angle)], rgb_size - 1);
            if ((screen_size / 2 - y) <= half)
                memcpy(buf + (y * row_len + i) * rgb_size, rgb, rgb_size);
            else
                memcpy(buf + (y * row_len + i) * rgb_size, "\033[38;2;255;255;255m ", rgb_size);
        }
        y = screen_size / 2;
        while (y < screen_size)
        {
            if (ray->obj && ray->obj->texture && half > 0 && (int)(ray->dist / MAX_DIST * 10) < TEXTURE_DIST)
                memcpy(rgb, ray->obj->texture->texture[texture_row(y, screen_size, half, ray->obj->texture->y)][texture_column(ray, board->player->angle + ray_angle)], rgb_size - 1);
            if ((y - screen_size / 2 + 1) <= half)
                memcpy(buf + (y * row_len + i) * rgb_size, rgb, rgb_size);
            else
                memcpy(buf + (y * row_len + i) * rgb_size, "\033[38;2;255;255;255m_", rgb_size);
            y++;
        }
        angle += fov / nb_ray;
        free(ray);
        i++;
    }
    size_t  r = 0;
    size_t  w = 0;
    char    last[19] = {0};

    while (r < total * rgb_size)
    {
        if (buf[r + 19] == '\n')
        {
            memcpy(buf + w, "\033[K\n", 4);
            w += 4;
            r += rgb_size;
            continue ;
        }
        if (buf[r + 19] != ' ' && memcmp(last, buf + r, 19) != 0)
        {
            memcpy(last, buf + r, 19);
            memmove(buf + w, buf + r, 19);
            w += 19;
        }
        buf[w++] = buf[r + 19];
        r += rgb_size;
    }
    if (w > 0 && buf[w - 1] == '\n')
        w--;
    write(1, "\033[H", 3);
    write(1, buf, w);
    write(1, "\033[J", 3);
    free(buf);
}