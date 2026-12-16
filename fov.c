#include <stdlib.h>
#include "fov.h"

t_fov *create_fov()
{
    t_fov *fov = malloc(sizeof(t_fov));
    fov->fov = FOV;
    fov->vel = 0;
    fov->sprint_fov = FOV * 1.25;
    return (fov);
}

void sprint_fov(t_fov *fov)
{
    if (fov->fov < fov->sprint_fov)
    {
        fov->vel++;
        fov->fov += fov->vel;
        if (fov->fov > fov->sprint_fov)
            fov->fov = fov->sprint_fov;
        return ;
    }
    fov->fov = fov->sprint_fov;
    fov->vel = 0;
}

void normal_fov(t_fov *fov)
{
    if (fov->fov > FOV)
    {
        fov->vel--;
        fov->fov += fov->vel;
        if (fov->fov < FOV)
            fov->fov = FOV;
        return ;
    }
    fov->fov = FOV;
    fov->vel = 0;
}