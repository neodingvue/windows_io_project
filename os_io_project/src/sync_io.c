#include "io_test.h"
#include "timer.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int get_file_size_by_fd(int fd, size_t *file_size) {
    struct stat st;
    if (fstat(fd, &st) != 0) {
        perror("fstat 获取文件大小失败");
        return -1;
    }
    *file_size = (size_t) st.st_size;
    return 0;
}

/**
 * Run blocking synchronous I/O test using open/read/close.
 *
 * This corresponds to blocking I/O in OS courses: the calling thread enters the
 * kernel through read and waits until the requested file data is returned.
 */
int run_sync_io_test(const char *file_path, size_t buffer_size, IoTestResult *result) {
    int fd = -1;
    unsigned char *buffer = NULL;
    size_t file_size = 0;
    size_t total_read = 0;
    size_t next_progress = IO_PROGRESS_STEP_BYTES;
    long read_calls = 0;
    Timer timer;

    if (result == NULL || buffer_size == 0) {
        fprintf(stderr, "同步 I/O 参数错误\n");
        return -1;
    }

    fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        perror("同步 I/O 打开文件失败");
        return -1;
    }

    if (get_file_size_by_fd(fd, &file_size) != 0) {
        close(fd);
        return -1;
    }

    buffer = (unsigned char *) malloc(buffer_size);
    if (buffer == NULL) {
        perror("同步 I/O 分配缓冲区失败");
        close(fd);
        return -1;
    }

    timer_start(&timer);
    for (;;) {
        ssize_t nread = read(fd, buffer, buffer_size);
        if (nread < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("同步 I/O read 失败");
            free(buffer);
            close(fd);
            return -1;
        }
        if (nread == 0) {
            break;
        }
        total_read += (size_t) nread;
        read_calls++;
        if (total_read >= next_progress || total_read == file_size) {
            append_io_progress_csv(DEFAULT_IO_PROGRESS_FILE,
                                   "sync_read",
                                   buffer_size,
                                   total_read,
                                   file_size,
                                   current_time_seconds() - timer.start_seconds);
            while (next_progress <= total_read) {
                next_progress += IO_PROGRESS_STEP_BYTES;
            }
        }
    }
    timer_stop(&timer);

    free(buffer);
    close(fd);

    memset(result, 0, sizeof(*result));
    snprintf(result->model, sizeof(result->model), "sync_read");
    snprintf(result->file_path, sizeof(result->file_path), "%s", file_path);
    result->file_size = total_read;
    result->buffer_size = buffer_size;
    result->time_seconds = timer_elapsed_seconds(&timer);
    result->throughput_mbps = result->time_seconds > 0.0
                              ? ((double) total_read / MB_BYTES) / result->time_seconds
                              : 0.0;
    result->syscall_count = read_calls;

    if (total_read != file_size) {
        fprintf(stderr, "同步 I/O 警告：实际读取字节数与文件大小不一致\n");
    }
    return 0;
}
