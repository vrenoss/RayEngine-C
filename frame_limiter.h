#ifndef FRAME_LIMITER_H
# define FRAME_LIMITER_H

# include <time.h>

# define FPS 120
# define FPS_BASED 60
# define MAX_DT 0.1
# define FRAME_TIME (1000000000L / FPS)

void    frame_limit(struct timespec start);
double	get_delta_time();

#endif