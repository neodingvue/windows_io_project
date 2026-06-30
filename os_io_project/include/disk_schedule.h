#ifndef OS_IO_PROJECT_DISK_SCHEDULE_H
#define OS_IO_PROJECT_DISK_SCHEDULE_H

#include <stddef.h>

#define MAX_DISK_REQUESTS 128
#define MAX_DISK_ORDER 256

typedef enum DiskDirection {
    DIRECTION_DOWN = -1,
    DIRECTION_UP = 1
} DiskDirection;

typedef struct DiskScheduleResult {
    char algorithm[32];
    int order[MAX_DISK_ORDER];
    size_t order_count;
    int total_seek_length;
    double average_seek_length;
} DiskScheduleResult;

void run_all_disk_schedules(void);
int write_disk_schedule_csv(const char *csv_path, const DiskScheduleResult *results, size_t count);

void simulate_fcfs(const int *requests, size_t count, int initial_head, DiskScheduleResult *result);
void simulate_sstf(const int *requests, size_t count, int initial_head, DiskScheduleResult *result);
void simulate_scan(const int *requests, size_t count, int initial_head, int min_track, int max_track,
                   DiskDirection direction, DiskScheduleResult *result);
void simulate_cscan(const int *requests, size_t count, int initial_head, int min_track, int max_track,
                    DiskDirection direction, DiskScheduleResult *result);
void simulate_look(const int *requests, size_t count, int initial_head, DiskDirection direction,
                   DiskScheduleResult *result);
void simulate_clook(const int *requests, size_t count, int initial_head, DiskDirection direction,
                    DiskScheduleResult *result);

#endif
