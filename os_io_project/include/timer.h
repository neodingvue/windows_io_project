#ifndef OS_IO_PROJECT_TIMER_H
#define OS_IO_PROJECT_TIMER_H

typedef struct Timer {
    double start_seconds;
    double end_seconds;
} Timer;

double current_time_seconds(void);
void timer_start(Timer *timer);
void timer_stop(Timer *timer);
double timer_elapsed_seconds(const Timer *timer);

#endif
