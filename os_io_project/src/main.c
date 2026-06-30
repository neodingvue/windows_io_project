#include "common.h"
#include "disk_schedule.h"
#include "io_test.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

static const size_t BUFFER_SIZES[] = {
        4 * 1024,
        16 * 1024,
        64 * 1024,
        256 * 1024,
        1024 * 1024
};

static const size_t BUFFER_SIZE_COUNT = sizeof(BUFFER_SIZES) / sizeof(BUFFER_SIZES[0]);

static int file_exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

static void normalize_working_directory(void) {
    if (file_exists("include/common.h")) {
        return;
    }
    if (file_exists("os_io_project/include/common.h")) {
        if (chdir("os_io_project") != 0) {
            perror("切换到 os_io_project 工作目录失败");
        }
        return;
    }
    if (file_exists("../os_io_project/include/common.h")) {
        if (chdir("../os_io_project") != 0) {
            perror("从构建目录切换到 os_io_project 工作目录失败");
        }
    }
}

static void wait_for_enter(void) {
    int ch;
    printf("\n按 Enter 返回菜单...");
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void print_menu(void) {
    print_separator();
    printf("基于 C 语言的 macOS 文件 I/O 模型对比与磁盘调度算法模拟\n");
    printf("I/O 模型：同步阻塞 I/O / mmap 内存映射 I/O / POSIX AIO 异步 I/O\n");
    printf("磁盘调度：FCFS / SSTF / SCAN / C-SCAN / LOOK / C-LOOK\n");
    print_separator();
    printf("1. 生成测试文件\n");
    printf("2. 运行同步 I/O 测试（open + read + close）\n");
    printf("3. 运行 mmap I/O 测试（mmap + 缺页加载）\n");
    printf("4. 运行 POSIX AIO 测试（aio_read + aio_error + aio_return）\n");
    printf("5. 运行三种 I/O 模型完整对比\n");
    printf("6. 运行磁盘调度算法模拟（FCFS/SSTF/SCAN/C-SCAN/LOOK/C-LOOK）\n");
    printf("7. 退出\n");
    printf("请选择：");
}

static int ensure_test_file(void) {
    struct stat st;
    const off_t expected_size = (off_t) DEFAULT_TEST_FILE_SIZE_MB * 1024 * 1024;

    if (stat(DEFAULT_TEST_FILE, &st) != 0) {
        printf("未找到 %s，将先生成默认 %d MB 测试文件。\n",
               DEFAULT_TEST_FILE, DEFAULT_TEST_FILE_SIZE_MB);
        return generate_test_file(DEFAULT_TEST_FILE, DEFAULT_TEST_FILE_SIZE_MB);
    }
    if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "%s 不是普通文件，请检查 data 目录。\n", DEFAULT_TEST_FILE);
        return -1;
    }
    if (st.st_size == expected_size) {
        return 0;
    }

    printf("%s 当前大小不是 %d MB，将重新生成测试文件。\n",
           DEFAULT_TEST_FILE, DEFAULT_TEST_FILE_SIZE_MB);
    return generate_test_file(DEFAULT_TEST_FILE, DEFAULT_TEST_FILE_SIZE_MB);
}

static void append_and_report_io_result(const IoTestResult *result) {
    char cwd[PATH_MAX];

    if (append_io_result_csv(DEFAULT_IO_RESULT_FILE, result) == 0) {
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("已追加 1 条结果到：%s/%s\n", cwd, DEFAULT_IO_RESULT_FILE);
        } else {
            printf("已追加 1 条结果到：%s\n", DEFAULT_IO_RESULT_FILE);
        }
    }
}

static void run_sync_group(void) {
    if (ensure_test_file() != 0) {
        return;
    }
    if (reset_io_progress_csv(DEFAULT_IO_PROGRESS_FILE) != 0) {
        return;
    }

    for (size_t i = 0; i < BUFFER_SIZE_COUNT; ++i) {
        IoTestResult result;
        print_separator();
        printf("同步阻塞 I/O 测试，缓冲区：%zu KB\n", BUFFER_SIZES[i] / 1024);
        if (run_sync_io_test(DEFAULT_TEST_FILE, BUFFER_SIZES[i], &result) == 0) {
            print_io_result(&result);
            append_and_report_io_result(&result);
        }
    }
    printf("I/O 测试结果已写入：%s\n", DEFAULT_IO_RESULT_FILE);
}

static void run_mmap_single(void) {
    IoTestResult result;

    if (ensure_test_file() != 0) {
        return;
    }
    if (reset_io_progress_csv(DEFAULT_IO_PROGRESS_FILE) != 0) {
        return;
    }

    print_separator();
    printf("mmap 内存映射 I/O 测试\n");
    if (run_mmap_io_test(DEFAULT_TEST_FILE, &result) == 0) {
        print_io_result(&result);
        append_and_report_io_result(&result);
        printf("I/O 测试结果已写入：%s\n", DEFAULT_IO_RESULT_FILE);
    }
}

static void run_aio_group(void) {
    if (ensure_test_file() != 0) {
        return;
    }
    if (reset_io_progress_csv(DEFAULT_IO_PROGRESS_FILE) != 0) {
        return;
    }

    for (size_t i = 0; i < BUFFER_SIZE_COUNT; ++i) {
        IoTestResult result;
        print_separator();
        printf("POSIX AIO 测试，缓冲区：%zu KB\n", BUFFER_SIZES[i] / 1024);
        if (run_aio_io_test(DEFAULT_TEST_FILE, BUFFER_SIZES[i], &result) == 0) {
            print_io_result(&result);
            append_and_report_io_result(&result);
        }
    }
    printf("I/O 测试结果已写入：%s\n", DEFAULT_IO_RESULT_FILE);
}

static void run_full_io_comparison(void) {
    IoTestResult mmap_result;

    if (ensure_test_file() != 0) {
        return;
    }
    if (reset_io_progress_csv(DEFAULT_IO_PROGRESS_FILE) != 0) {
        return;
    }

    for (size_t i = 0; i < BUFFER_SIZE_COUNT; ++i) {
        IoTestResult result;
        print_separator();
        printf("同步阻塞 I/O 测试，缓冲区：%zu KB\n", BUFFER_SIZES[i] / 1024);
        if (run_sync_io_test(DEFAULT_TEST_FILE, BUFFER_SIZES[i], &result) == 0) {
            print_io_result(&result);
            append_and_report_io_result(&result);
        }
    }

    print_separator();
    printf("mmap 内存映射 I/O 测试\n");
    if (run_mmap_io_test(DEFAULT_TEST_FILE, &mmap_result) == 0) {
        print_io_result(&mmap_result);
        append_and_report_io_result(&mmap_result);
    }

    for (size_t i = 0; i < BUFFER_SIZE_COUNT; ++i) {
        IoTestResult result;
        print_separator();
        printf("POSIX AIO 测试，缓冲区：%zu KB\n", BUFFER_SIZES[i] / 1024);
        if (run_aio_io_test(DEFAULT_TEST_FILE, BUFFER_SIZES[i], &result) == 0) {
            print_io_result(&result);
            append_and_report_io_result(&result);
        }
    }

    printf("完整 I/O 对比结果已写入：%s\n", DEFAULT_IO_RESULT_FILE);
}

int main(void) {
    int choice = 0;
    int ch;

    normalize_working_directory();

    for (;;) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            print_error_message("输入无效，请输入 1 到 7 的数字");
            return 1;
        }
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

        switch (choice) {
            case 1:
                generate_test_file(DEFAULT_TEST_FILE, DEFAULT_TEST_FILE_SIZE_MB);
                wait_for_enter();
                break;
            case 2:
                run_sync_group();
                wait_for_enter();
                break;
            case 3:
                run_mmap_single();
                wait_for_enter();
                break;
            case 4:
                run_aio_group();
                wait_for_enter();
                break;
            case 5:
                run_full_io_comparison();
                wait_for_enter();
                break;
            case 6:
                run_all_disk_schedules();
                wait_for_enter();
                break;
            case 7:
                printf("退出程序。\n");
                return 0;
            default:
                print_error_message("菜单项不存在");
                wait_for_enter();
                break;
        }
    }
}
