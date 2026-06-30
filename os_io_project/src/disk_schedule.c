#include "disk_schedule.h"
#include "common.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static int compare_int_asc(const void *left, const void *right) {
    int a = *(const int *) left;
    int b = *(const int *) right;
    return (a > b) - (a < b);
}

static int compare_int_desc(const void *left, const void *right) {
    return -compare_int_asc(left, right);
}

static void init_result(DiskScheduleResult *result, const char *algorithm) {
    memset(result, 0, sizeof(*result));
    snprintf(result->algorithm, sizeof(result->algorithm), "%s", algorithm);
}

static void add_order(DiskScheduleResult *result, int track) {
    if (result->order_count < MAX_DISK_ORDER) {
        result->order[result->order_count++] = track;
    }
}

static void finish_result(DiskScheduleResult *result, size_t request_count) {
    if (request_count == 0) {
        result->average_seek_length = 0.0;
    } else {
        result->average_seek_length = (double) result->total_seek_length / (double) request_count;
    }
}

static void move_to_track(DiskScheduleResult *result, int *head, int track) {
    result->total_seek_length += abs(track - *head);
    *head = track;
    add_order(result, track);
}

static int copy_requests(const int *requests, size_t count, int *copy) {
    if (requests == NULL || copy == NULL || count > MAX_DISK_REQUESTS) {
        return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        copy[i] = requests[i];
    }
    return 0;
}

/**
 * FCFS: visit requests in arrival order.
 */
void simulate_fcfs(const int *requests, size_t count, int initial_head, DiskScheduleResult *result) {
    int head = initial_head;

    init_result(result, "FCFS");
    for (size_t i = 0; i < count; ++i) {
        move_to_track(result, &head, requests[i]);
    }
    finish_result(result, count);
}

/**
 * SSTF: repeatedly choose the unvisited request nearest to current head.
 */
void simulate_sstf(const int *requests, size_t count, int initial_head, DiskScheduleResult *result) {
    int visited[MAX_DISK_REQUESTS] = {0};
    int head = initial_head;

    init_result(result, "SSTF");
    for (size_t served = 0; served < count; ++served) {
        int best_index = -1;
        int best_distance = INT_MAX;

        for (size_t i = 0; i < count; ++i) {
            int distance;
            if (visited[i]) {
                continue;
            }
            distance = abs(requests[i] - head);
            if (distance < best_distance) {
                best_distance = distance;
                best_index = (int) i;
            }
        }

        if (best_index >= 0) {
            visited[best_index] = 1;
            move_to_track(result, &head, requests[best_index]);
        }
    }
    finish_result(result, count);
}

/**
 * SCAN: move like an elevator until disk boundary, then reverse.
 */
void simulate_scan(const int *requests, size_t count, int initial_head, int min_track, int max_track,
                   DiskDirection direction, DiskScheduleResult *result) {
    int sorted[MAX_DISK_REQUESTS];
    int head = initial_head;

    init_result(result, "SCAN");
    if (copy_requests(requests, count, sorted) != 0) {
        return;
    }
    qsort(sorted, count, sizeof(int), compare_int_asc);

    if (direction == DIRECTION_UP) {
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] >= initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
        if (head != max_track) {
            move_to_track(result, &head, max_track);
        }
        for (size_t i = count; i > 0; --i) {
            if (sorted[i - 1] < initial_head) {
                move_to_track(result, &head, sorted[i - 1]);
            }
        }
    } else {
        for (size_t i = count; i > 0; --i) {
            if (sorted[i - 1] <= initial_head) {
                move_to_track(result, &head, sorted[i - 1]);
            }
        }
        if (head != min_track) {
            move_to_track(result, &head, min_track);
        }
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] > initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
    }
    finish_result(result, count);
}

/**
 * C-SCAN: move in one direction, jump to the opposite boundary, continue.
 */
void simulate_cscan(const int *requests, size_t count, int initial_head, int min_track, int max_track,
                    DiskDirection direction, DiskScheduleResult *result) {
    int sorted[MAX_DISK_REQUESTS];
    int head = initial_head;

    init_result(result, "C-SCAN");
    if (copy_requests(requests, count, sorted) != 0) {
        return;
    }
    qsort(sorted, count, sizeof(int), compare_int_asc);

    if (direction == DIRECTION_UP) {
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] >= initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
        if (head != max_track) {
            move_to_track(result, &head, max_track);
        }
        move_to_track(result, &head, min_track);
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] < initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
    } else {
        for (size_t i = count; i > 0; --i) {
            if (sorted[i - 1] <= initial_head) {
                move_to_track(result, &head, sorted[i - 1]);
            }
        }
        if (head != min_track) {
            move_to_track(result, &head, min_track);
        }
        move_to_track(result, &head, max_track);
        for (size_t i = count; i > 0; --i) {
            if (sorted[i - 1] > initial_head) {
                move_to_track(result, &head, sorted[i - 1]);
            }
        }
    }
    finish_result(result, count);
}

/**
 * LOOK: SCAN variant that reverses at the last request, not at disk boundary.
 */
void simulate_look(const int *requests, size_t count, int initial_head, DiskDirection direction,
                   DiskScheduleResult *result) {
    int sorted[MAX_DISK_REQUESTS];
    int head = initial_head;

    init_result(result, "LOOK");
    if (copy_requests(requests, count, sorted) != 0) {
        return;
    }
    qsort(sorted, count, sizeof(int), compare_int_asc);

    if (direction == DIRECTION_UP) {
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] >= initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
        for (size_t i = count; i > 0; --i) {
            if (sorted[i - 1] < initial_head) {
                move_to_track(result, &head, sorted[i - 1]);
            }
        }
    } else {
        for (size_t i = count; i > 0; --i) {
            if (sorted[i - 1] <= initial_head) {
                move_to_track(result, &head, sorted[i - 1]);
            }
        }
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] > initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
    }
    finish_result(result, count);
}

/**
 * C-LOOK: C-SCAN variant that jumps between the last and first request only.
 */
void simulate_clook(const int *requests, size_t count, int initial_head, DiskDirection direction,
                    DiskScheduleResult *result) {
    int sorted[MAX_DISK_REQUESTS];
    int head = initial_head;

    init_result(result, "C-LOOK");
    if (copy_requests(requests, count, sorted) != 0) {
        return;
    }
    qsort(sorted, count, sizeof(int), compare_int_asc);

    if (direction == DIRECTION_UP) {
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] >= initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] < initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
    } else {
        qsort(sorted, count, sizeof(int), compare_int_desc);
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] <= initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
        for (size_t i = 0; i < count; ++i) {
            if (sorted[i] > initial_head) {
                move_to_track(result, &head, sorted[i]);
            }
        }
    }
    finish_result(result, count);
}

static void print_order(const DiskScheduleResult *result) {
    for (size_t i = 0; i < result->order_count; ++i) {
        printf("%d", result->order[i]);
        if (i + 1 < result->order_count) {
            printf(" -> ");
        }
    }
}

static void print_disk_result(const DiskScheduleResult *result) {
    printf("算法：%s\n", result->algorithm);
    printf("访问顺序：");
    print_order(result);
    printf("\n");
    printf("总寻道长度：%d\n", result->total_seek_length);
    printf("平均寻道长度：%.2f\n", result->average_seek_length);
}

static int disk_csv_header_state(const char *csv_path) {
    const char *expected_header = "run_id,timestamp,algorithm,access_order,total_seek_length,average_seek_length\n";
    struct stat st;
    char header[128];
    FILE *fp;

    if (stat(csv_path, &st) != 0) {
        if (errno == ENOENT) {
            return 1;
        }
        perror("检查磁盘调度 CSV 文件失败");
        return -1;
    }
    if (st.st_size == 0) {
        return 1;
    }

    fp = fopen(csv_path, "r");
    if (fp == NULL) {
        perror("读取磁盘调度 CSV 表头失败");
        return -1;
    }
    if (fgets(header, sizeof(header), fp) == NULL) {
        fclose(fp);
        return 1;
    }
    fclose(fp);

    return strcmp(header, expected_header) == 0 ? 0 : 2;
}

/**
 * Write all disk schedule results to CSV.
 */
int write_disk_schedule_csv(const char *csv_path, const DiskScheduleResult *results, size_t count) {
    FILE *fp;
    long run_id = (long) time(NULL);
    int header_state;

    if (mkdir("result", 0755) != 0 && errno != EEXIST) {
        perror("创建 result 目录失败");
        return -1;
    }
    header_state = disk_csv_header_state(csv_path);
    if (header_state < 0) {
        return -1;
    }

    fp = fopen(csv_path, header_state == 2 ? "w" : "a");
    if (fp == NULL) {
        perror("写入磁盘调度 CSV 失败");
        return -1;
    }

    if (header_state != 0) {
        fprintf(fp, "run_id,timestamp,algorithm,access_order,total_seek_length,average_seek_length\n");
    }
    for (size_t i = 0; i < count; ++i) {
        fprintf(fp, "%ld,%ld,%s,\"", run_id, (long) time(NULL), results[i].algorithm);
        for (size_t j = 0; j < results[i].order_count; ++j) {
            fprintf(fp, "%d", results[i].order[j]);
            if (j + 1 < results[i].order_count) {
                fprintf(fp, "->");
            }
        }
        fprintf(fp, "\",%d,%.6f\n", results[i].total_seek_length, results[i].average_seek_length);
    }

    fclose(fp);
    return 0;
}

/**
 * Run the default OS-course disk scheduling experiment.
 */
void run_all_disk_schedules(void) {
    const int min_track = 0;
    const int max_track = 199;
    const int initial_head = 53;
    const DiskDirection direction = DIRECTION_UP;
    const int requests[] = {98, 183, 37, 122, 14, 124, 65, 67};
    const size_t request_count = sizeof(requests) / sizeof(requests[0]);
    DiskScheduleResult results[6];

    simulate_fcfs(requests, request_count, initial_head, &results[0]);
    simulate_sstf(requests, request_count, initial_head, &results[1]);
    simulate_scan(requests, request_count, initial_head, min_track, max_track, direction, &results[2]);
    simulate_cscan(requests, request_count, initial_head, min_track, max_track, direction, &results[3]);
    simulate_look(requests, request_count, initial_head, direction, &results[4]);
    simulate_clook(requests, request_count, initial_head, direction, &results[5]);

    printf("磁道范围：%d 到 %d\n", min_track, max_track);
    printf("初始磁头位置：%d\n", initial_head);
    printf("初始方向：向大磁道号方向\n");
    printf("请求序列：98, 183, 37, 122, 14, 124, 65, 67\n");
    print_separator();

    for (size_t i = 0; i < 6; ++i) {
        print_disk_result(&results[i]);
        print_separator();
    }

    if (write_disk_schedule_csv(DEFAULT_DISK_RESULT_FILE, results, 6) == 0) {
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("已追加 6 条磁盘调度结果到：%s/%s\n", cwd, DEFAULT_DISK_RESULT_FILE);
        } else {
            printf("已追加 6 条磁盘调度结果到：%s\n", DEFAULT_DISK_RESULT_FILE);
        }
    }
}
