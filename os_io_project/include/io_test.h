#ifndef OS_IO_PROJECT_IO_TEST_H
#define OS_IO_PROJECT_IO_TEST_H

#include "common.h"

int generate_test_file(const char *file_path, size_t size_mb);

int run_sync_io_test(const char *file_path, size_t buffer_size, IoTestResult *result);
int run_mmap_io_test(const char *file_path, IoTestResult *result);
int run_aio_io_test(const char *file_path, size_t buffer_size, IoTestResult *result);

void print_io_result(const IoTestResult *result);
int append_io_result_csv(const char *csv_path, const IoTestResult *result);
int reset_io_result_csv(const char *csv_path);
int reset_io_progress_csv(const char *csv_path);
int append_io_progress_csv(const char *csv_path,
                           const char *model,
                           size_t buffer_size,
                           size_t bytes_done,
                           size_t total_bytes,
                           double elapsed_seconds);

#endif
