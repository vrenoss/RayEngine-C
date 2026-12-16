#include "texture.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

static int inser(char *str, const char *insert, int position)
{
    int len = strlen(str);
    int lenInsert = strlen(insert);

    memmove(str + position + lenInsert,
            str + position,
            len - position + 1);
    memcpy(str + position, insert, lenInsert);
    return position + lenInsert;
}

static char *get_num(char *str, int cell, int k, char *num_str)
{
    int i = 0;
    int group = 0;
    int val = 0;

    while (str[i] && group < cell)
    {
        if (str[i] == '|')
            group++;
        i++;
    }
    while (str[i] && k > 0)
    {
        if (str[i] == ':')
            k--;
        i++;
    }
    while (isdigit(str[i]))
    {
        val = val * 10 + (str[i] - '0');
        i++;
    }
    if (val > 255)
        val = 255;
    snprintf(num_str, 4, "%03d", val);
    return (num_str);
}

static int to_256(char *str, int cell, char *num_str)
{
    int r = atoi(get_num(str, cell, 0, num_str));
    int g = atoi(get_num(str, cell, 1, num_str));
    int b = atoi(get_num(str, cell, 2, num_str));

    return (16 + 36 * (r * 6 / 256) + 6 * (g * 6 / 256) + (b * 6 / 256));
}

static t_texture *str_texture(char tex_str[][MAX_TW], int h)
{
    t_texture   *texture;
    int         i = 0;
    int         j = 0;
    int         idx;
    char        num_str[4];

    texture = malloc(sizeof(t_texture));
    if (!texture)
        return (NULL);
    texture->y = h;
    texture->x = 1;
    while (tex_str[0][i])
    {
        if (tex_str[0][i] == '|')
            texture->x++;
        i++;
    }
    texture->texture = malloc(texture->y * sizeof(char **));
    i = 0;
    while (i < h)
    {
        texture->texture[i] = malloc(texture->x * sizeof(char *));
        j = 0;
        while (j < texture->x)
        {
            texture->texture[i][j] = malloc(12);
            strcpy(texture->texture[i][j], "\033[38;5;m");
            idx = to_256(tex_str[i], j, num_str);
            snprintf(num_str, 4, "%03d", idx);
            inser(texture->texture[i][j], num_str, 7);
            j++;
        }
        i++;
    }
    return (texture);
}

t_texture *load_texture(char *file_name)
{
    FILE *fichier;
    char tex_str[MAX_TH][MAX_TW];
    int i = 0;
    t_texture *texture;

    fichier = fopen(file_name, "r");
    if (fichier == NULL)
    {
        write(2, "File open failed", 16);
        return NULL;
    }
    while (i < MAX_TH && fgets(tex_str[i], MAX_TW, fichier) != NULL)
    {
        tex_str[i][strcspn(tex_str[i], "\n")] = '\0';
        i++;
    }
    fclose(fichier);
    texture = str_texture(tex_str, i);
    return texture;
}

void free_texture(t_texture *tex)
{
    int i = 0;
    int j;

    if (!tex)
        return ;
    while (i < tex->y)
    {
        j = 0;
        while (j < tex->x)
            free(tex->texture[i][j++]);
        free(tex->texture[i]);
        i++;
    }
    free(tex->texture);
    free(tex);
}