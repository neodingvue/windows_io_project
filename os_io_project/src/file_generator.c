#include "io_test.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int ensure_parent_directories(void) {
    if (mkdir("data", 0755) != 0 && errno != EEXIST) {
        perror("创建 data 目录失败");
        return -1;
    }
    if (mkdir("result", 0755) != 0 && errno != EEXIST) {
        perror("创建 result 目录失败");
        return -1;
    }
    return 0;
}

/**
 * Generate a binary test file with deterministic byte content.
 *
 * The file is intentionally filled by write calls instead of truncate only, so
 * later read/mmap/aio tests touch real file data.
 */
int generate_test_file(const char *file_path, size_t size_mb) {
    const size_t block_size = 1024 * 1024;
    const size_t total_bytes = size_mb * block_size;
    size_t written_total = 0;
    unsigned char *buffer = NULL;
    int fd = -1;

    if (ensure_parent_directories() != 0) {
        return -1;
    }

    buffer = (unsigned char *) malloc(block_size);
    if (buffer == NULL) {
        perror("分配测试文件缓冲区失败");
        return -1;
    }

    for (size_t i = 0; i < block_size; ++i) {
        buffer[i] = (unsigned char) (i % 251);
    }

    fd = open(file_path, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd < 0) {
        perror("创建测试文件失败");
        free(buffer);
        return -1;
    }

    printf("正在生成测试文件：%s，大小：%zu MB\n", file_path, size_mb);
    while (written_total < total_bytes) {
        size_t remain = total_bytes - written_total;
        size_t to_write = remain < block_size ? remain : block_size;
        ssize_t written = write(fd, buffer, to_write);
        if (written < 0) {
            perror("写入测试文件失败");
            close(fd);
            free(buffer);
            return -1;
        }
        if (written == 0) {
            fprintf(stderr, "写入测试文件异常：write 返回 0\n");
            close(fd);
            free(buffer);
            return -1;
        }
        written_total += (size_t) written;
    }

    if (fsync(fd) != 0) {
        perror("fsync 测试文件失败");
        close(fd);
        free(buffer);
        return -1;
    }

    close(fd);
    free(buffer);
    printf("测试文件生成完成。\n");
    return 0;
}
