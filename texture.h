#ifndef TEXTURE_H
# define TEXTURE_H

typedef struct s_texture
{
    char    ***texture;
    int     x;
    int     y;
}   t_texture;

#define TEXTURE_DIST 8
#define MAX_TH 2048
#define MAX_TW 2048

t_texture	*load_texture(char *file_name);
void		free_texture(t_texture *tex);

# endif