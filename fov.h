#ifndef FOV_H
# define FOV_H

#define FOV 70

typedef struct s_fov
{
    int fov;
    int vel;
    int sprint_fov;
}	t_fov;

t_fov   *create_fov();
void    sprint_fov(t_fov *fov);
void    normal_fov(t_fov *fov);

# endif