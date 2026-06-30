#include "io_test.h"
#include "timer.h"

#include <aio.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/**
 * Run a simple POSIX AIO test using aio_read/aio_error/aio_return.
 *
 * For teaching clarity this version submits one asynchronous read request at a
 * time, then polls aio_error until completion. This demonstrates asynchronous
 * I/O request submission and completion checking. It is conceptually similar to
 * Windows Overlapped I/O, but uses POSIX aio_read instead of FILE_FLAG_OVERLAPPED,
 * OVERLAPPED, ReadFile, or IOCP.
 */
int run_aio_io_test(const char *file_path, size_t buffer_size, IoTestResult *result) {
    int fd = -1;
    struct stat st;
    unsigned char *buffer = NULL;
    size_t file_size = 0;
    size_t total_read = 0;
    size_t next_progress = IO_PROGRESS_STEP_BYTES;
    off_t offset = 0;
    long aio_submit_count = 0;
    Timer timer;

    if (result == NULL || buffer_size == 0) {
        fprintf(stderr, "POSIX AIO 参数错误\n");
        return -1;
    }

    fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        perror("POSIX AIO 打开文件失败");
        return -1;
    }

    if (fstat(fd, &st) != 0) {
        perror("POSIX AIO fstat 失败");
        close(fd);
        return -1;
    }
    file_size = (size_t) st.st_size;

    buffer = (unsigned char *) malloc(buffer_size);
    if (buffer == NULL) {
        perror("POSIX AIO 分配缓冲区失败");
        close(fd);
        return -1;
    }

    timer_start(&timer);
    while ((size_t) offset < file_size) {
        struct aiocb request;
        size_t remain = file_size - (size_t) offset;
        size_t to_read = remain < buffer_size ? remain : buffer_size;
        int aio_status;
        ssize_t completed_bytes;

        memset(&request, 0, sizeof(request));
        request.aio_fildes = fd;
        request.aio_buf = buffer;
        request.aio_nbytes = to_read;
        request.aio_offset = offset;
        request.aio_sigevent.sigev_notify = SIGEV_NONE;

        if (aio_read(&request) != 0) {
            perror("POSIX AIO aio_read 提交失败");
            free(buffer);
            close(fd);
            return -1;
        }
        aio_submit_count++;

        do {
            aio_status = aio_error(&request);
        } while (aio_status == EINPROGRESS);

        if (aio_status != 0) {
            errno = aio_status;
            perror("POSIX AIO 异步读取失败");
            free(buffer);
            close(fd);
            return -1;
        }

        completed_bytes = aio_return(&request);
        if (completed_bytes < 0) {
            perror("POSIX AIO aio_return 失败");
            free(buffer);
            close(fd);
            return -1;
        }
        if (completed_bytes == 0) {
            break;
        }

        total_read += (size_t) completed_bytes;
        offset += completed_bytes;
        if (total_read >= next_progress || total_read == file_size) {
            append_io_progress_csv(DEFAULT_IO_PROGRESS_FILE,
                                   "posix_aio",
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
    snprintf(result->model, sizeof(result->model), "posix_aio");
    snprintf(result->file_path, sizeof(result->file_path), "%s", file_path);
    result->file_size = total_read;
    result->buffer_size = buffer_size;
    result->time_seconds = timer_elapsed_seconds(&timer);
    result->throughput_mbps = result->time_seconds > 0.0
                              ? ((double) total_read / MB_BYTES) / result->time_seconds
                              : 0.0;
    result->syscall_count = aio_submit_count;

    return 0;
}
