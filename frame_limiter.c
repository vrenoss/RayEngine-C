#include "frame_limiter.h"

//temporaire juste pour commencer le projet

void frame_limit(struct timespec start)
{
    struct timespec end;
    struct timespec delay;
    long elapsed;
    long remaining;

    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = (end.tv_sec - start.tv_sec) * 1000000000L
        + (end.tv_nsec - start.tv_nsec);
    remaining = FRAME_TIME - elapsed;
    if (remaining > 0)
    {
        delay.tv_sec = remaining / 1000000000L;
        delay.tv_nsec = remaining % 1000000000L;
        nanosleep(&delay, NULL);
    }
}