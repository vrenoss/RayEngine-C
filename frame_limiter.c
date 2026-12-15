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

static double now_seconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

double get_delta_time(void)
{
    static double last = 0.0;
    static int    initialized = 0;
    double        current;
    double        dt;

    current = now_seconds();
    if (!initialized)
    {
        last = current;
        initialized = 1;
        return (1.0);
    }
    dt = current - last;
    last = current;
    if (dt > MAX_DT)
        dt = MAX_DT;
    return (dt * FPS_BASED);
}