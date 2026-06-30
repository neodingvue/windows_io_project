#include "io_test.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

static long progress_run_id = 0;
static int progress_test_id = 0;
static int progress_last_display_test_id = 0;
static double progress_last_display_percent = 0.0;
static char progress_last_model[32] = "";
static size_t progress_last_buffer_size = 0;

static int ensure_result_directory(void) {
    if (mkdir("result", 0755) != 0 && errno != EEXIST) {
        perror("创建 result 目录失败");
        return -1;
    }
    return 0;
}

static int csv_needs_header(const char *csv_path) {
    struct stat st;

    if (stat(csv_path, &st) != 0) {
        if (errno == ENOENT) {
            return 1;
        }
        perror("检查 I/O CSV 文件失败");
        return -1;
    }
    return st.st_size == 0;
}

/**
 * Print one I/O test result to the terminal.
 */
void print_io_result(const IoTestResult *result) {
    if (result == NULL) {
        return;
    }

    printf("模型：%s\n", result->model);
    printf("文件大小：%.2f MB\n", (double) result->file_size / MB_BYTES);
    if (result->buffer_size > 0) {
        printf("缓冲区大小：%zu KB\n", result->buffer_size / 1024);
    } else {
        printf("缓冲区大小：不适用\n");
    }
    printf("耗时：%.6f 秒\n", result->time_seconds);
    printf("吞吐率：%.2f MB/s\n", result->throughput_mbps);
    printf("read/aio/mmap 计数：%ld\n", result->syscall_count);
}

/**
 * Reset the I/O result CSV and write its header.
 */
int reset_io_result_csv(const char *csv_path) {
    FILE *fp;

    if (ensure_result_directory() != 0) {
        return -1;
    }

    fp = fopen(csv_path, "w");
    if (fp == NULL) {
        perror("重置 I/O CSV 文件失败");
        return -1;
    }

    fprintf(fp, "model,file_size,buffer_size,time_seconds,throughput_MBps,syscall_count\n");
    fclose(fp);
    return 0;
}

/**
 * Append one I/O test result to CSV.
 */
int append_io_result_csv(const char *csv_path, const IoTestResult *result) {
    FILE *fp;
    int needs_header;

    if (result == NULL) {
        return -1;
    }
    if (ensure_result_directory() != 0) {
        return -1;
    }
    needs_header = csv_needs_header(csv_path);
    if (needs_header < 0) {
        return -1;
    }

    fp = fopen(csv_path, "a");
    if (fp == NULL) {
        perror("写入 I/O CSV 文件失败");
        return -1;
    }

    if (needs_header) {
        fprintf(fp, "model,file_size,buffer_size,time_seconds,throughput_MBps,syscall_count\n");
    }
    fprintf(fp, "%s,%zu,%zu,%.9f,%.6f,%ld\n",
            result->model,
            result->file_size,
            result->buffer_size,
            result->time_seconds,
            result->throughput_mbps,
            result->syscall_count);
    fclose(fp);
    return 0;
}

int reset_io_progress_csv(const char *csv_path) {
    FILE *fp;

    if (ensure_result_directory() != 0) {
        return -1;
    }

    fp = fopen(csv_path, "w");
    if (fp == NULL) {
        perror("重置 I/O 进度 CSV 文件失败");
        return -1;
    }

    progress_run_id = (long) time(NULL);
    progress_test_id = 0;
    progress_last_display_test_id = 0;
    progress_last_display_percent = 0.0;
    progress_last_model[0] = '\0';
    progress_last_buffer_size = 0;

    fprintf(fp, "run_id,test_id,timestamp,model,buffer_size,bytes_done,total_bytes,percent,elapsed_seconds,throughput_MBps\n");
    fclose(fp);
    return 0;
}

int append_io_progress_csv(const char *csv_path,
                           const char *model,
                           size_t buffer_size,
                           size_t bytes_done,
                           size_t total_bytes,
                           double elapsed_seconds) {
    FILE *fp;
    int needs_header;
    double percent = total_bytes > 0
                     ? ((double) bytes_done * 100.0) / (double) total_bytes
                     : 0.0;
    double throughput_mbps = elapsed_seconds > 0.0
                             ? ((double) bytes_done / MB_BYTES) / elapsed_seconds
                             : 0.0;

    if (model == NULL) {
        return -1;
    }
    if (ensure_result_directory() != 0) {
        return -1;
    }
    needs_header = csv_needs_header(csv_path);
    if (needs_header < 0) {
        return -1;
    }

    fp = fopen(csv_path, "a");
    if (fp == NULL) {
        perror("写入 I/O 进度 CSV 文件失败");
        return -1;
    }

    if (needs_header) {
        progress_run_id = (long) time(NULL);
        progress_test_id = 0;
        progress_last_display_test_id = 0;
        progress_last_display_percent = 0.0;
        progress_last_model[0] = '\0';
        progress_last_buffer_size = 0;
        fprintf(fp, "run_id,test_id,timestamp,model,buffer_size,bytes_done,total_bytes,percent,elapsed_seconds,throughput_MBps\n");
    }
    if (progress_run_id == 0) {
        progress_run_id = (long) time(NULL);
    }
    if (strcmp(progress_last_model, model) != 0 || progress_last_buffer_size != buffer_size) {
        progress_test_id++;
        snprintf(progress_last_model, sizeof(progress_last_model), "%s", model);
        progress_last_buffer_size = buffer_size;
    }
    fprintf(fp, "%ld,%d,%ld,%s,%zu,%zu,%zu,%.2f,%.9f,%.6f\n",
            progress_run_id,
            progress_test_id,
            (long) time(NULL),
            model,
            buffer_size,
            bytes_done,
            total_bytes,
            percent,
            elapsed_seconds,
            throughput_mbps);
    fclose(fp);

    if (progress_last_display_test_id != progress_test_id) {
        progress_last_display_test_id = progress_test_id;
        progress_last_display_percent = 0.0;
    }
    if (percent - progress_last_display_percent >= 5.0 || percent >= 100.0) {
        if (buffer_size > 0) {
            printf("\r进度：%s buffer=%zuKB %.2f%% %.2f MB/s",
                   model,
                   buffer_size / 1024,
                   percent,
                   throughput_mbps);
        } else {
            printf("\r进度：%s buffer=N/A %.2f%% %.2f MB/s",
                   model,
                   percent,
                   throughput_mbps);
        }
        if (percent >= 100.0) {
            printf("\n");
        }
        progress_last_display_percent = percent;
        fflush(stdout);
    }
    return 0;
}

/**
 * Print a visual separator.
 */
void print_separator(void) {
    printf("------------------------------------------------------------\n");
}

/**
 * Print a common error line in Chinese.
 */
void print_error_message(const char *message) {
    fprintf(stderr, "错误：%s\n", message);
}
