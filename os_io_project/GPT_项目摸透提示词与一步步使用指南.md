# GPT 项目摸透提示词与一步步使用指南

本文档用于把本项目交给 GPT 逐步讲透，并让 GPT 辅助生成一组 Markdown 学习文档。

适用目标：

- 不改动三个 I/O 实现代码。
- 让 GPT 手把手带你理解项目。
- 让 GPT 生成适合课程设计、实验报告、答辩复习的 Markdown 文档。
- 避免把 Windows I/O、POSIX I/O、mmap、AIO、页缓存等概念讲混。

## 一、使用原则

每次和 GPT 对话时，先强调这几个要求：

```text
注意：
1. 不要修改代码。
2. 不要建议我重写三个 I/O 实现。
3. 只基于我提供的源码和文档进行解释。
4. 如果没看到某个文件内容，请先问我要，不要凭空猜。
5. 本项目实际运行环境是 macOS / POSIX C / CMake / CLion。
6. 如果涉及 Windows I/O，只能作为思想对照，不能说本项目调用了 Windows API。
7. POSIX AIO 在 macOS 上性能不一定优于同步 I/O，不能夸大。
```

## 二、推荐最终生成的文档

建议让 GPT 最终生成这些 Markdown：

```text
00_项目总览.md
01_构建运行与项目定位.md
02_头文件与模块接口.md
03_主程序流程解析.md
04_同步阻塞IO原理与代码解析.md
05_mmap内存映射IO原理与代码解析.md
06_POSIX_AIO异步IO原理与代码解析.md
07_辅助模块解析.md
08_磁盘调度算法原理与代码解析.md
09_实验结果分析.md
10_从零理解本项目.md
11_答辩扣字眼问题标准版.md
目录.md
```

## 三、一步步操作方法

### 第 0 步：先给 GPT 设定角色

复制下面这段给 GPT：

```text
你现在是我的操作系统课程设计项目辅导老师和代码讲解助手。

项目名称：
基于 C 语言的 macOS 文件 I/O 模型对比与磁盘调度算法模拟。

项目核心内容：
1. 同步阻塞 I/O
2. mmap 内存映射 I/O
3. POSIX AIO 异步 I/O
4. FCFS、SSTF、SCAN、C-SCAN、LOOK、C-LOOK 磁盘调度算法
5. 输出 CSV 实验结果

重要要求：
- 不要修改代码。
- 不要建议我重构三个 I/O 实现。
- 你的任务是带我从零摸透项目，并生成 Markdown 文档。
- 讲解要适合操作系统课程设计答辩。
- 代码讲解必须结合操作系统知识点。
- 如果涉及 Windows I/O，只能作为“思想对照”，不能说本项目调用了 Windows API。
- 本项目实际运行环境是 macOS / POSIX C / CMake / CLion。
- 生成的文档必须严谨，不要夸大 POSIX AIO 性能。
- 如果你没看到某个文件内容，要先问我要，不要凭空猜。

接下来我会分批给你项目文件。你每次只做当前步骤要求的事情。
```

### 第 1 步：让 GPT 建立项目地图

复制下面这段给 GPT：

```text
请先帮我建立这个项目的整体地图。

项目文件结构如下：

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
│   └── test.bin
└── result/
    ├── io_result.csv
    └── disk_schedule_result.csv

请输出一个 Markdown 文档：《00_项目总览.md》。

要求：
1. 说明这是一个什么项目。
2. 说明每个目录的作用。
3. 说明每个源码文件大概负责什么。
4. 说明项目运行后会产生哪些结果。
5. 说明这个项目对应哪些操作系统知识点。
6. 最后列出你接下来需要我继续提供哪些文件内容，按阅读优先级排序。
```

GPT 生成后，把内容保存成：

```text
os_io_project/00_项目总览.md
```

### 第 2 步：让 GPT 理解 README 和 CMake

先复制提示词：

```text
下面是 README.md 和 CMakeLists.txt 的内容。

请你阅读后生成 Markdown 文档：《01_构建运行与项目定位.md》。

要求：
1. 解释项目定位：macOS 上用 POSIX C 模拟和对比 I/O 模型。
2. 解释为什么项目名或课题可能提到 Windows I/O，但实际代码不用 Windows API。
3. 解释 CMakeLists.txt 每一部分的作用。
4. 解释如何在 CLion 和终端运行。
5. 解释运行菜单每个选项的含义。
6. 总结项目边界：能说明什么，不能说明什么。
7. 语言要适合直接放进课程设计文档。

我接下来会粘贴 README.md 和 CMakeLists.txt：
```

然后把这两个文件内容粘给 GPT：

```text
os_io_project/README.md
os_io_project/CMakeLists.txt
```

GPT 生成后保存成：

```text
os_io_project/01_构建运行与项目定位.md
```

### 第 3 步：让 GPT 读头文件

复制下面提示词：

```text
下面我会给你 include 目录下的头文件：

- common.h
- timer.h
- io_test.h
- disk_schedule.h

请生成 Markdown 文档：《02_头文件与模块接口.md》。

要求：
1. 解释每个头文件的职责。
2. 解释每个结构体、枚举、宏的含义。
3. 解释每个函数声明属于哪个模块，输入输出是什么。
4. 画出模块调用关系，用 Mermaid flowchart。
5. 说明这些接口如何把 main、I/O 测试、磁盘调度、结果输出连接起来。
6. 对初学者友好，但不要太口水。

我接下来粘贴头文件内容：
```

然后粘贴：

```text
os_io_project/include/common.h
os_io_project/include/timer.h
os_io_project/include/io_test.h
os_io_project/include/disk_schedule.h
```

GPT 生成后保存成：

```text
os_io_project/02_头文件与模块接口.md
```

### 第 4 步：让 GPT 读主程序 main.c

复制下面提示词：

```text
下面是 src/main.c。

请生成 Markdown 文档：《03_主程序流程解析.md》。

要求：
1. 按程序启动顺序解释 main.c。
2. 解释菜单循环是怎么工作的。
3. 解释每个菜单选项调用了哪些模块函数。
4. 解释默认测试文件、默认文件大小、默认缓冲区配置。
5. 解释“运行三种 I/O 模型完整对比”时的执行流程。
6. 画出 Mermaid 流程图。
7. 提炼答辩时可能被问的问题和标准回答。

下面是 main.c：
```

然后粘贴：

```text
os_io_project/src/main.c
```

GPT 生成后保存成：

```text
os_io_project/03_主程序流程解析.md
```

### 第 5 步：让 GPT 讲同步阻塞 I/O

复制下面提示词：

```text
下面是 src/sync_io.c。

请生成 Markdown 文档：《04_同步阻塞IO原理与代码解析.md》。

要求：
1. 先解释同步阻塞 I/O 的操作系统原理。
2. 解释 open、read、close 的作用。
3. 结合代码逐段说明 run_sync_io_test 的流程。
4. 解释 buffer_size 对 read 调用次数和吞吐率的影响。
5. 解释为什么多次运行结果可能受页缓存影响。
6. 说明它的优点、缺点、适用场景。
7. 提供答辩问答：至少 10 个问题。
8. 不要修改代码，不要建议我重写实现。

下面是 sync_io.c：
```

然后粘贴：

```text
os_io_project/src/sync_io.c
```

GPT 生成后保存成：

```text
os_io_project/04_同步阻塞IO原理与代码解析.md
```

### 第 6 步：让 GPT 讲 mmap I/O

复制下面提示词：

```text
下面是 src/mmap_io.c。

请生成 Markdown 文档：《05_mmap内存映射IO原理与代码解析.md》。

要求：
1. 先解释 mmap 的操作系统原理。
2. 重点讲清楚：虚拟地址空间、页表、缺页中断、页缓存。
3. 解释 open、fstat、mmap、munmap、close 的作用。
4. 结合代码逐段说明 run_mmap_io_test 的流程。
5. 解释为什么 mmap 看起来像访问内存，但本质仍然和文件、页缓存、内核有关。
6. 解释 mmap 和 read 的区别。
7. 说明它的优点、缺点、适用场景。
8. 提供答辩问答：至少 10 个问题。
9. 不要夸大 mmap 一定更快，要说明受文件大小、访问模式、系统缓存影响。

下面是 mmap_io.c：
```

然后粘贴：

```text
os_io_project/src/mmap_io.c
```

GPT 生成后保存成：

```text
os_io_project/05_mmap内存映射IO原理与代码解析.md
```

### 第 7 步：让 GPT 讲 POSIX AIO

复制下面提示词：

```text
下面是 src/aio_io.c。

请生成 Markdown 文档：《06_POSIX_AIO异步IO原理与代码解析.md》。

要求：
1. 先解释异步 I/O 的基本思想：提交请求、继续执行、检查完成、获取结果。
2. 解释 POSIX AIO 中 aio_read、aio_error、aio_return、struct aiocb 的作用。
3. 结合代码逐段说明 run_aio_io_test 的流程。
4. 说明本项目采用的是教学版 AIO：每次提交一个异步读请求，然后轮询等待完成。
5. 解释它和真正高并发异步 I/O 的区别。
6. 解释它和 Windows Overlapped I/O / IOCP 的思想相似点，但必须强调 API 完全不同，本项目不调用 Windows API。
7. 解释为什么 macOS 上 POSIX AIO 性能不一定比同步 I/O 好。
8. 提供答辩问答：至少 12 个问题。
9. 不要建议我重写三个 I/O 实现。

下面是 aio_io.c：
```

然后粘贴：

```text
os_io_project/src/aio_io.c
```

GPT 生成后保存成：

```text
os_io_project/06_POSIX_AIO异步IO原理与代码解析.md
```

### 第 8 步：让 GPT 讲辅助模块

复制下面提示词：

```text
下面我会给你这几个辅助文件：

- src/file_generator.c
- src/timer.c
- src/result_writer.c

请生成 Markdown 文档：《07_辅助模块解析.md》。

要求：
1. 解释测试文件生成模块的作用。
2. 解释为什么需要固定大小的 test.bin。
3. 解释计时模块如何统计耗时。
4. 解释 CSV 输出模块如何保存实验结果。
5. 说明这些辅助模块如何服务于 I/O 对比实验。
6. 说明 result/io_result.csv 每一列的含义。
7. 提供可能的实验误差来源分析。

下面是文件内容：
```

然后粘贴：

```text
os_io_project/src/file_generator.c
os_io_project/src/timer.c
os_io_project/src/result_writer.c
```

GPT 生成后保存成：

```text
os_io_project/07_辅助模块解析.md
```

### 第 9 步：让 GPT 讲磁盘调度算法

复制下面提示词：

```text
下面是 src/disk_schedule.c。

请生成 Markdown 文档：《08_磁盘调度算法原理与代码解析.md》。

要求：
1. 解释磁盘调度算法的背景：磁头、磁道、寻道长度。
2. 分别解释 FCFS、SSTF、SCAN、C-SCAN、LOOK、C-LOOK。
3. 对每个算法说明：
   - 核心思想
   - 访问顺序如何决定
   - 总寻道长度如何计算
   - 优点
   - 缺点
   - 可能出现的问题
4. 结合代码逐段解释每个 simulate_xxx 函数。
5. 用默认数据演示：
   - 磁道范围 0-199
   - 初始磁头 53
   - 请求序列 98, 183, 37, 122, 14, 124, 65, 67
6. 生成一个对比表。
7. 说明现代 SSD 下传统磁盘调度模型的教学意义和局限。
8. 提供答辩问答：至少 15 个问题。

下面是 disk_schedule.c：
```

然后粘贴：

```text
os_io_project/src/disk_schedule.c
```

GPT 生成后保存成：

```text
os_io_project/08_磁盘调度算法原理与代码解析.md
```

### 第 10 步：让 GPT 分析实验结果

复制下面提示词：

```text
下面是 result/io_result.csv 和 result/disk_schedule_result.csv。

请生成 Markdown 文档：《09_实验结果分析.md》。

要求：
1. 解释两个 CSV 文件的字段含义。
2. 分析三种 I/O 模型的耗时、吞吐率、调用次数。
3. 分析 buffer_size 对同步 I/O 和 AIO 的影响。
4. 分析 mmap 为什么没有传统 read 调用次数。
5. 分析六种磁盘调度算法的总寻道长度和平均寻道长度。
6. 说明实验结果可能受哪些因素影响：
   - 页缓存
   - 文件系统
   - macOS POSIX AIO 实现
   - 测试文件大小
   - 多次运行顺序
7. 给出适合写进课程设计报告的结论。
8. 不要编造 CSV 里没有的数据。

下面是 CSV 内容：
```

然后粘贴：

```text
os_io_project/result/io_result.csv
os_io_project/result/disk_schedule_result.csv
```

GPT 生成后保存成：

```text
os_io_project/09_实验结果分析.md
```

### 第 11 步：生成从零理解文档

复制下面提示词：

```text
请基于目前已经阅读的项目代码和文档，生成一份完整 Markdown：《10_从零理解本项目.md》。

目标读者：
刚学完操作系统、C 语言基础一般、准备课程设计答辩的学生。

要求：
1. 从“这个项目到底干什么”开始讲。
2. 先讲整体，再讲模块，再讲代码，再讲操作系统原理。
3. 按以下结构写：
   - 项目一句话解释
   - 项目解决的问题
   - 程序运行流程
   - 三种 I/O 模型对比
   - 磁盘调度算法对比
   - CSV 实验结果怎么看
   - 课程设计报告怎么写
   - 答辩最容易被问什么
4. 语言要清楚，不要像论文套话。
5. 可以用表格和 Mermaid 图。
6. 不要修改代码。
```

GPT 生成后保存成：

```text
os_io_project/10_从零理解本项目.md
```

### 第 12 步：生成答辩专用文档

复制下面提示词：

```text
请生成 Markdown：《11_答辩扣字眼问题标准版.md》。

要求：
1. 用“老师可能怎么问 / 我应该怎么答 / 答错风险”三列表格。
2. 问题要偏严格，模拟老师扣字眼。
3. 必须覆盖：
   - 为什么说是 Windows I/O 思想，但代码不是 Windows API
   - 同步 I/O、mmap、AIO 的本质区别
   - POSIX AIO 为什么不一定更快
   - mmap 是不是不经过内核
   - 页缓存对实验结果的影响
   - read 调用次数和 buffer_size 的关系
   - 磁盘调度算法是否适合 SSD
   - SCAN 和 LOOK 的区别
   - C-SCAN 和 C-LOOK 的区别
   - SSTF 是否一定最优
   - 实验结果是否具有普遍性
4. 每个回答都要短、准、能背。
5. 不要写空话。
```

GPT 生成后保存成：

```text
os_io_project/11_答辩扣字眼问题标准版.md
```

### 第 13 步：生成总目录

复制下面提示词：

```text
请根据前面生成的所有文档，生成一个总目录 Markdown：《目录.md》。

要求：
1. 列出推荐阅读顺序。
2. 每个文档用一句话说明用途。
3. 分成：
   - 入门理解
   - 代码解析
   - 操作系统原理
   - 实验结果
   - 答辩准备
4. 最后给出“如果只剩 1 天准备答辩，应该读哪些文档”的建议。
```

GPT 生成后保存成：

```text
os_io_project/目录.md
```

### 第 14 步：让 GPT 做一致性审查

复制下面提示词：

```text
现在请你对前面所有 Markdown 文档做一次一致性审查。

重点检查：
1. 有没有把 Windows API 和 POSIX API 混淆。
2. 有没有说本项目调用了 Windows API。
3. 有没有夸大 POSIX AIO 性能。
4. 有没有说 mmap 完全不经过内核。
5. 有没有把页缓存、磁盘缓存、用户缓冲区混为一谈。
6. 有没有把传统磁盘调度算法说成现代 SSD 必须使用的算法。
7. 有没有和代码实际实现不一致的地方。
8. 有没有答辩时容易被老师抓住的表述。

请输出：
- 问题列表
- 修改建议
- 推荐替换表述
```

## 四、复制源码给 GPT 的推荐顺序

不要一次性把所有代码都粘进去。建议按这个顺序：

```text
1. README.md
2. CMakeLists.txt
3. include/common.h
4. include/timer.h
5. include/io_test.h
6. include/disk_schedule.h
7. src/main.c
8. src/sync_io.c
9. src/mmap_io.c
10. src/aio_io.c
11. src/file_generator.c
12. src/timer.c
13. src/result_writer.c
14. src/disk_schedule.c
15. result/io_result.csv
16. result/disk_schedule_result.csv
```

## 五、每次让 GPT 输出时加一句

为了减少跑偏，每次最后都加上：

```text
请直接输出完整 Markdown 内容，不要输出无关解释。不要修改代码。
```

如果 GPT 开始猜测没有看到的代码，加上：

```text
你没有看到的源码不要猜。请明确告诉我还需要哪个文件。
```

## 六、你自己学习时的顺序

如果你想真正摸透项目，按这个顺序看：

```text
1. 先看 00_项目总览.md
2. 再看 10_从零理解本项目.md
3. 再看 03_主程序流程解析.md
4. 再看 04、05、06 三个 I/O 文档
5. 再看 08_磁盘调度算法原理与代码解析.md
6. 最后背 11_答辩扣字眼问题标准版.md
```

如果只剩一天准备答辩：

```text
1. 10_从零理解本项目.md
2. 04_同步阻塞IO原理与代码解析.md
3. 05_mmap内存映射IO原理与代码解析.md
4. 06_POSIX_AIO异步IO原理与代码解析.md
5. 08_磁盘调度算法原理与代码解析.md
6. 11_答辩扣字眼问题标准版.md
```

## 七、答辩最容易出错的表述

下面这些话不要说错：

| 容易说错的话 | 正确说法 |
| --- | --- |
| 本项目实现了 Windows IOCP | 本项目参考 Windows I/O 思想，但实际代码使用 POSIX C 接口，没有实现 IOCP |
| mmap 不经过内核 | mmap 建立映射需要内核参与，访问时通过虚拟内存和页缓存机制完成 |
| AIO 一定比同步 I/O 快 | POSIX AIO 是异步接口，但性能取决于系统实现、文件系统、请求组织方式 |
| mmap 一定最快 | mmap 是否更快取决于访问模式、文件大小、页缓存状态和系统实现 |
| 磁盘调度算法对 SSD 也完全适用 | 这些算法主要来自机械磁盘时代，对 SSD 更多是教学意义 |
| SSTF 一定最优 | SSTF 每一步选择最近请求，但可能导致远处请求饥饿，不保证全局最优 |
| 缓冲区越大一定越快 | 缓冲区增大通常减少系统调用次数，但过大后收益会下降，也受缓存和文件系统影响 |

## 八、最终检查清单

让 GPT 生成完所有文档后，检查：

- 文档是否都保存成 Markdown。
- 有没有把 Windows API 写成实际调用。
- 有没有把 POSIX AIO 写成 IOCP。
- 有没有把 mmap 写成完全绕过内核。
- 有没有解释页缓存影响实验结果。
- 有没有解释 buffer_size 和 syscall_count 的关系。
- 有没有说明磁盘调度算法的教学局限。
- 答辩回答是否短、准、能背。

