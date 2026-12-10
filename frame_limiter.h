#ifndef FRAME_LIMITER_H
# define FRAME_LIMITER_H

# include <time.h>

# define FPS 60
# define FRAME_TIME (1000000000L / FPS)

void    frame_limit(struct timespec start);

#endif