#ifndef OS_IO_PROJECT_COMMON_H
#define OS_IO_PROJECT_COMMON_H

#include <stddef.h>

#define DEFAULT_TEST_FILE "data/test.bin"
#define DEFAULT_IO_RESULT_FILE "result/io_result.csv"
#define DEFAULT_IO_PROGRESS_FILE "result/io_progress.csv"
#define DEFAULT_DISK_RESULT_FILE "result/disk_schedule_result.csv"

#define DEFAULT_TEST_FILE_SIZE_MB 100
#define IO_PROGRESS_STEP_BYTES (1024 * 1024)
#define MB_BYTES (1024.0 * 1024.0)

typedef enum IoModel {
    IO_MODEL_SYNC = 0,
    IO_MODEL_MMAP = 1,
    IO_MODEL_AIO = 2
} IoModel;

typedef struct IoTestResult {
    char model[32];
    char file_path[256];
    size_t file_size;
    size_t buffer_size;
    double time_seconds;
    double throughput_mbps;
    long syscall_count;
} IoTestResult;

void print_separator(void);
void print_error_message(const char *message);

#endif
