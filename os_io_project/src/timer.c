#include "timer.h"

#include <time.h>

/**
 * Return a monotonic timestamp in seconds.
 *
 * CLOCK_MONOTONIC avoids errors caused by wall-clock changes while tests run.
 */
double current_time_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double) ts.tv_sec + (double) ts.tv_nsec / 1000000000.0;
}

/**
 * Start a timer.
 */
void timer_start(Timer *timer) {
    if (timer == 0) {
        return;
    }
    timer->start_seconds = current_time_seconds();
    timer->end_seconds = timer->start_seconds;
}

/**
 * Stop a timer.
 */
void timer_stop(Timer *timer) {
    if (timer == 0) {
        return;
    }
    timer->end_seconds = current_time_seconds();
}

/**
 * Return elapsed seconds between timer_start and timer_stop.
 */
double timer_elapsed_seconds(const Timer *timer) {
    if (timer == 0) {
        return 0.0;
    }
    return timer->end_seconds - timer->start_seconds;
}
