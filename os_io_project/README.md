# 基于 C 语言的 macOS 文件 I/O 模型对比与磁盘调度算法模拟

## 1. 项目简介

本项目是操作系统课程设计实验项目，使用 C 语言在 macOS 上实现文件 I/O 模型对比和磁盘调度算法模拟。

项目参考 Windows 文件 I/O 模型思想，包括同步 I/O、内存映射文件、Overlapped I/O、IOCP 等概念；但由于实验环境是 macOS，实际可运行代码全部采用 POSIX C 接口实现，不调用 Windows API。

主要功能：

- 对比同步阻塞 I/O、内存映射 I/O、POSIX 异步 I/O。
- 统计读取耗时、文件大小、吞吐率、调用次数。
- 模拟 FCFS、SSTF、SCAN、C-SCAN、LOOK、C-LOOK 六种磁盘调度算法。
- 输出 CSV 结果，便于写实验报告和绘图。

## 2. 实验环境

- 操作系统：macOS
- 开发工具：CLion
- 构建工具：CMake
- 编程语言：C
- C 标准：C11
- 主要系统接口：open、read、write、close、fstat、mmap、munmap、aio_read、aio_error、aio_return

## 3. 编译方法

### CLion

1. 打开 CLion。
2. 选择 `Open`。
3. 打开本目录 `os_io_project`。
4. 等待 CMake 自动加载。
5. 选择运行目标 `os_io_project`。
6. 点击 Run。

### 终端

```bash
cd os_io_project
cmake -S . -B build
cmake --build build
./build/os_io_project
```

## 4. 运行方法

程序启动后显示菜单：

```text
1. 生成测试文件
2. 运行同步 I/O 测试
3. 运行 mmap I/O 测试
4. 运行 POSIX AIO 测试
5. 运行三种 I/O 模型完整对比
6. 运行磁盘调度算法模拟
7. 退出
```

建议首次运行时选择 `1` 生成测试文件。若直接运行测试，程序也会自动生成默认测试文件。

默认测试文件：

- 路径：`data/test.bin`
- 大小：100 MB

## 5. 项目结构

```text
os_io_project/
├── CMakeLists.txt
├── README.md
├── TECH_SOURCES.md
├── include/
│   ├── common.h
│   ├── timer.h
│   ├── io_test.h
│   └── disk_schedule.h
├── src/
│   ├── main.c
│   ├── timer.c
│   ├── file_generator.c
│   ├── sync_io.c
│   ├── mmap_io.c
│   ├── aio_io.c
│   ├── disk_schedule.c
│   └── result_writer.c
├── data/
│   └── .gitkeep
└── result/
    └── .gitkeep
```

## 6. 三种 I/O 模型说明

### 同步阻塞 I/O

同步阻塞 I/O 使用 `open`、`read`、`close`。程序调用 `read` 后进入内核态，线程等待数据读取完成后才继续执行。

本项目测试缓冲区大小：

- 4 KB
- 16 KB
- 64 KB
- 256 KB
- 1 MB

记录指标：

- 读取耗时
- 读取总字节数
- 吞吐率 MB/s
- `read` 调用次数

### 内存映射 I/O

内存映射 I/O 使用 `open`、`fstat`、`mmap`、`munmap`、`close`。文件被映射到进程虚拟地址空间，程序通过访问内存地址扫描文件内容。

操作系统课程对应知识点：

- 虚拟内存
- 页表
- 缺页中断
- 页缓存
- 用户态和内核态协作

### POSIX 异步 I/O

POSIX AIO 使用 `aio_read`、`aio_error`、`aio_return`。本项目采用简单教学版本：每次提交一个异步读请求，然后轮询等待完成。

这体现了操作系统课程中的异步 I/O 请求提交、I/O 完成检查、请求队列和完成通知思想。它和 Windows Overlapped I/O 在思想上类似，但 API 完全不同。

注意：macOS 上 POSIX AIO 可用于课程实验，但不同 macOS 版本和文件系统上的实现细节可能不同，性能不一定优于同步 I/O。即使 POSIX AIO 在某些环境中表现受限，同步 I/O 和 mmap 模型仍可正常运行。

## 7. 磁盘调度算法说明

默认测试数据：

- 磁道范围：0 到 199
- 初始磁头位置：53
- 初始移动方向：向大磁道号方向
- 请求序列：98, 183, 37, 122, 14, 124, 65, 67

实现算法：

- FCFS：先来先服务，按请求到达顺序访问。
- SSTF：最短寻道时间优先，每次选择离当前磁头最近的请求。
- SCAN：电梯算法，向一个方向移动到磁盘边界后反向。
- C-SCAN：循环扫描，到边界后跳到另一端继续同方向扫描。
- LOOK：不走到磁盘边界，只到当前方向最后一个请求后反向。
- C-LOOK：不走到磁盘边界，只在请求的最大值和最小值之间循环。

每种算法输出：

- 算法名称
- 访问顺序
- 总寻道长度
- 平均寻道长度

## 8. 实验结果如何查看

I/O 测试结果：

```text
result/io_result.csv
```

字段：

```text
model,file_size,buffer_size,time_seconds,throughput_MBps,syscall_count
```

磁盘调度结果：

```text
result/disk_schedule_result.csv
```

字段：

```text
algorithm,access_order,total_seek_length,average_seek_length
```

可以用 Numbers、Excel、Python、R 或 gnuplot 读取 CSV 并画图。

## 9. 注意事项

- 本项目只使用 C 语言，不使用 C++。
- 本项目可在 macOS + CLion + CMake 环境中编译运行。
- 本项目不调用 Windows API，因此不需要 Windows 环境。
- `data/test.bin` 默认大小为 100 MB，生成后会占用磁盘空间。
- 多次运行 I/O 测试时，结果可能受页缓存影响。第一次读取通常更接近冷缓存，后续读取可能因为缓存而变快。
- POSIX AIO 在 macOS 上适合展示异步 I/O 的基本思想，实际性能结果要结合平台实现解释。
- 如果需要重新测试，可以删除 `data/test.bin` 后重新选择菜单 `1` 生成文件。

## 10. 报告写作建议

可以按以下结构撰写课程设计报告：

1. 课题背景：说明文件 I/O 是操作系统的重要功能，涉及系统调用、内核缓冲、页缓存、虚拟内存和设备调度。
2. 实验目标：比较同步 I/O、mmap、异步 I/O 的运行特征，并模拟常见磁盘调度算法。
3. 技术来源：引用 `TECH_SOURCES.md` 中的 Microsoft Learn、Apple 文档和本地 man 手册。
4. 总体设计：画出模块结构图，说明 `main.c`、I/O 测试模块、磁盘调度模块、CSV 输出模块之间的关系。
5. I/O 模型实现：分别解释同步阻塞 I/O、内存映射 I/O、POSIX AIO 的核心代码和操作系统原理。
6. 磁盘调度实现：列出默认请求序列，比较六种算法的访问顺序和总寻道长度。
7. 实验结果分析：用 CSV 数据绘制吞吐率柱状图、缓冲区大小影响图、磁盘调度总寻道长度对比图。
8. Windows 模型对照：说明项目参考 Windows I/O 模型思想，但实际代码基于 macOS/POSIX 实现。
9. 问题与改进：讨论页缓存影响、AIO 平台差异、真实 SSD 与传统磁盘调度模型差异。
10. 总结：归纳不同 I/O 模型和调度算法的适用场景。
