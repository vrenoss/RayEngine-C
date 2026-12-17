#include "test.h"
#include "obj.h"
#include "mob.h"
#include "raycast.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static t_ray *setup_default(void)
{
    t_ray *ray = malloc(sizeof(t_ray));

    if (!ray)
        return (NULL);
    ray->dist = 0;
    ray->charset = "@%#*+=-:. ";
    ray->charset_size = strlen(ray->charset);
    ray->obj = NULL;
    ray->mobs = malloc(MAX_MOB * sizeof(t_mob));
    ray->nb_mobs = 0;
    return (ray);
}

static void free_ray(t_ray *ray)
{
    if (!ray)
        return ;
    free(ray->mobs);
    free(ray);
}

t_ray *raycast(t_board *board, double angle)
{
    double  max_dist = MAX_DIST;
    t_ray   *ray;
    double  step = 0.2;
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
		i = 0;
		while (i < board->nb_mobs)
		{
			double r = board->mobs[i]->width / 2.0;
			double dx = ray->x - (board->mobs[i]->x + r);
			double dy = ray->y - (board->mobs[i]->y + r);

			if (dx * dx + dy * dy <= r * r)
			{
				if (ray->nb_mobs == 0)
				{
					board->mobs[i]->dist = ray->dist;
					add_mob_ray(ray, board->mobs[i]);
				}
				break ;
			}
			i++;
		}
    }
    ray->dist = MAX_DIST;
    return (ray);
}

static int  texture_column(t_ray *ray, double angle)
{
    if (!in_obj((int)(ray->x - cos(angle) * 0.2), (int)ray->y, ray->obj))
        return ((int)((ray->y - ray->obj->y) / ray->obj->height * ray->obj->texture->x));
    return ((int)((ray->x - ray->obj->x) / ray->obj->width * ray->obj->texture->x));
}	

static int texture_row(double y, size_t screen_h, double half, size_t texture_h)
{
    double pos;

    if (half <= 0)
        return (0);
    pos = (y - ((double)screen_h / 2.0) + half)
        / (2.0 * half);
    if (pos < 0)
        pos = 0;
    if (pos >= 1)
        pos = 0.999999;
    return ((int)(pos * texture_h));
}

static size_t   compress_256(char *buf, size_t len)
{
    size_t  r = 0;
    size_t  w = 0;
    int     last = -1;
    int     cur;
    char    c;
    char    *p;

    while (r < len)
    {
        p = buf + r;
        c = p[11];
        if (c == '\n')
        {
            memcpy(buf + w, "\033[K\n", 4);
            w += 4;
        }
        else
        {
            cur = (p[7] - '0') * 100 + (p[8] - '0') * 10 + (p[9] - '0');
            if (c != ' ' && cur != last)
            {
                last = cur;
                w += snprintf(buf + w, 12, "\033[38;5;%dm", cur);
            }
            buf[w++] = c;
        }
        r += 12;
    }
    return (w);
}

void	display_raycast(t_board *board, size_t nb_ray, size_t screen_h , double fov)
{
    size_t  i = 0;
    double  angle = -fov / 2;
    double  ray_angle;
    size_t  y;
    double  half;
	double  half_mob;
    size_t  screen_size = screen_h;
    size_t  row_len = nb_ray + 1;
    size_t  total = row_len * screen_size;
    t_ray   *ray;
    char    *buf;
    char    c;
    int     rgb_size = 12;
    char    rgb[12];
	char    rgb_mob[12];
	int 	use_tex;
	int 	col;
	int     col_mob = 0;
	double  mob_h = 0;

    buf = malloc(total * rgb_size);
    if (!buf)
        return ;
    y = 0;
    while (y < screen_size)
	{
        memcpy(buf + (y++ * row_len + nb_ray) * rgb_size, "\033[38;5;231m\n", rgb_size);
	}
	while (i < nb_ray)
	{
		ray_angle = angle * DEG_TO_RAD;
		ray = raycast(board, ray_angle);
		ray->dist = ray->dist * cos(ray_angle);
		half = (screen_size / ray->dist * SCREEN_SIZE) / 2;
		half_mob = 0;
		mob_h = 0;
		if (ray->nb_mobs > 0)
		{
			double dx = ray->mobs[0]->x + ray->mobs[0]->width / 2.0 - (board->player->x + board->player->width / 2.0);
			double dy = ray->mobs[0]->y + ray->mobs[0]->width / 2.0 - (board->player->y + board->player->height / 2.0);
			double depth = dx * cos(board->player->angle) + dy * sin(board->player->angle);

			if (depth < 0.5)
				depth = 0.5;
			half_mob = (screen_size / depth * SCREEN_SIZE) / 2;
			mob_h = 2 * half_mob * ray->mobs[0]->size;
			if (ray->mobs[0]->texture)
			{
				double lat = -dx * sin(board->player->angle) + dy * cos(board->player->angle);
				double u = (depth * tan(ray_angle) - lat) / ray->mobs[0]->width + 0.5;

				u = fmax(0.0, fmin(u, 0.999999));
				col_mob = (int)(u * ray->mobs[0]->texture->x);
			}
		}
		if (half < 0)
			half = 0;
		c = ray->charset[(int)(ray->dist / MAX_DIST * (ray->charset_size))];
		if (ray->obj && ray->obj->color)
			memcpy(rgb, ray->obj->color, rgb_size - 1);
		else
			memcpy(rgb, "\033[38;5;231m", rgb_size - 1);
		if (ray->nb_mobs > 0 && ray->mobs[0]->color)
			memcpy(rgb_mob, ray->mobs[0]->color, rgb_size - 1);
		else
			memcpy(rgb_mob, "\033[38;5;231m", rgb_size - 1);
		rgb[11] = c;
		rgb_mob[11] = '*';
		use_tex = (ray->obj && ray->obj->texture && half > 0
			&& (int)(ray->dist / MAX_DIST * 10) < TEXTURE_DIST);
		col = 0;
		if (use_tex)
			col = texture_column(ray, board->player->angle + ray_angle);

		y = screen_size / 2;
		while (y > 0)
		{
			y--;
			if (ray->nb_mobs > 0 && (screen_size / 2 - y) <= mob_h - half_mob)
			{
				if (ray->mobs[0]->texture)
					memcpy(rgb_mob, ray->mobs[0]->texture->texture[texture_row(y - (half_mob - mob_h / 2), screen_size, mob_h / 2, ray->mobs[0]->texture->y)][col_mob], rgb_size - 1);
				else;
					memcpy(buf + (y * row_len + i) * rgb_size, rgb_mob, rgb_size);
			}
			else if ((screen_size / 2 - y) <= half)
			{
				if (use_tex)
					memcpy(rgb, ray->obj->texture->texture[texture_row(y, screen_size, half, ray->obj->texture->y)][col], rgb_size - 1);
				memcpy(buf + (y * row_len + i) * rgb_size, rgb, rgb_size);
			}
			else
				memcpy(buf + (y * row_len + i) * rgb_size, "\033[38;5;231m ", rgb_size);
		}
		y = screen_size / 2;
		while (y < screen_size)
		{
			if (ray->nb_mobs > 0 && (y - screen_size / 2 + 1) <= half_mob && (y - screen_size / 2 + 1) > half_mob - mob_h)
			{
				if (ray->mobs[0]->texture)
					memcpy(rgb_mob, ray->mobs[0]->texture->texture[texture_row(y - (half_mob - mob_h / 2), screen_size, mob_h / 2, ray->mobs[0]->texture->y)][col_mob], rgb_size - 1);
				else;
					memcpy(buf + (y * row_len + i) * rgb_size, rgb_mob, rgb_size);
			}
			else if ((y - screen_size / 2 + 1) <= half)
			{
				if (use_tex)
					memcpy(rgb, ray->obj->texture->texture[texture_row(y, screen_size, half, ray->obj->texture->y)][col], rgb_size - 1);
				memcpy(buf + (y * row_len + i) * rgb_size, rgb, rgb_size);
			}
			else
				memcpy(buf + (y * row_len + i) * rgb_size, "\033[38;5;231m_", rgb_size);
			y++;
		}
		angle += fov / nb_ray;
		free_ray(ray);
		i++;
	}
	size_t  w = compress_256(buf, total * rgb_size);
    write(1, "\033[H", 3);
    write(1, buf, w);
    write(1, "\033[J", 3);

    free(buf);
}
