#include "io_test.h"
#include "timer.h"

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

/**
 * Run memory mapped I/O test using open/fstat/mmap/munmap/close.
 *
 * mmap maps file pages into the process virtual address space. The first access
 * to a not-yet-resident mapped page may trigger a page fault; the kernel then
 * resolves the virtual page through the page table, reads data into the page
 * cache if necessary, and maps that cached physical page into this process.
 */
int run_mmap_io_test(const char *file_path, IoTestResult *result) {
    int fd = -1;
    struct stat st;
    size_t file_size = 0;
    size_t next_progress = IO_PROGRESS_STEP_BYTES;
    unsigned char *mapped = NULL;
    volatile unsigned long checksum = 0;
    Timer timer;

    if (result == NULL) {
        fprintf(stderr, "mmap I/O 参数错误\n");
        return -1;
    }

    fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        perror("mmap I/O 打开文件失败");
        return -1;
    }

    if (fstat(fd, &st) != 0) {
        perror("mmap I/O fstat 失败");
        close(fd);
        return -1;
    }
    file_size = (size_t) st.st_size;
    if (file_size == 0) {
        fprintf(stderr, "mmap I/O 文件为空，无法映射\n");
        close(fd);
        return -1;
    }

    mapped = (unsigned char *) mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (mapped == MAP_FAILED) {
        perror("mmap I/O mmap 失败");
        close(fd);
        return -1;
    }

    timer_start(&timer);
    for (size_t i = 0; i < file_size; ++i) {
        checksum += mapped[i];
        if (i + 1 >= next_progress || i + 1 == file_size) {
            append_io_progress_csv(DEFAULT_IO_PROGRESS_FILE,
                                   "mmap",
                                   0,
                                   i + 1,
                                   file_size,
                                   current_time_seconds() - timer.start_seconds);
            while (next_progress <= i + 1) {
                next_progress += IO_PROGRESS_STEP_BYTES;
            }
        }
    }
    timer_stop(&timer);

    if (munmap(mapped, file_size) != 0) {
        perror("mmap I/O munmap 失败");
        close(fd);
        return -1;
    }
    close(fd);

    memset(result, 0, sizeof(*result));
    snprintf(result->model, sizeof(result->model), "mmap");
    snprintf(result->file_path, sizeof(result->file_path), "%s", file_path);
    result->file_size = file_size;
    result->buffer_size = 0;
    result->time_seconds = timer_elapsed_seconds(&timer);
    result->throughput_mbps = result->time_seconds > 0.0
                              ? ((double) file_size / MB_BYTES) / result->time_seconds
                              : 0.0;
    result->syscall_count = 1;

    (void) checksum;
    return 0;
}
