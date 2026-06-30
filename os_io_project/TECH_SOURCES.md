# TECH_SOURCES

## 1. 技术来源说明

本项目参考 Windows 文件 I/O 模型的设计思想，并使用 macOS/POSIX C 接口实现可运行实验。Windows API 相关内容仅用于理论对照和报告说明，不作为本项目可执行代码依赖。

本项目代码实现依据：

- macOS/POSIX 文件接口：`open`、`read`、`write`、`close`、`fstat`
- macOS/POSIX 内存映射接口：`mmap`、`munmap`
- POSIX 异步 I/O 接口：`aio_read`、`aio_error`、`aio_return`
- 操作系统课程 I/O 章节：I/O 控制方式、缓冲技术、磁盘调度算法

## 2. 为什么本项目不直接实现 Windows API

本项目实验环境是 macOS，不能直接调用 Windows API，例如：

- `CreateFile`
- `ReadFile`
- `WriteFile`
- `CreateFileMapping`
- `MapViewOfFile`
- `CreateIoCompletionPort`
- `GetQueuedCompletionStatus`

这些 API 依赖 Windows 系统调用、Windows 句柄对象、Windows I/O 管理器和 Windows 内核对象模型。macOS 下没有这些系统组件，因此本项目不编写依赖 Windows API 的可运行代码。

本项目采用的方式是：

- 报告和 Markdown 文档中说明 Windows 文件 I/O 模型思想。
- 实际代码使用 macOS 可运行的 POSIX C 接口完成等价实验模型。
- 对照 Windows 模型与 macOS/POSIX 实现的关系，便于操作系统课程理解。

## 3. Windows 文件 I/O 模型官方来源

Microsoft Learn 官方文档：

- Synchronous and Asynchronous I/O  
  https://learn.microsoft.com/en-us/windows/win32/fileio/synchronous-and-asynchronous-i-o
- I/O Completion Ports  
  https://learn.microsoft.com/en-us/windows/win32/fileio/i-o-completion-ports
- CreateIoCompletionPort function  
  https://learn.microsoft.com/en-us/windows/win32/api/ioapiset/nf-ioapiset-createiocompletionport
- CreateFileMapping function  
  https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createfilemappinga
- MapViewOfFile function  
  https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-mapviewoffile
- Overview of the Windows I/O Model  
  https://learn.microsoft.com/en-us/windows-hardware/drivers/kernel/overview-of-the-windows-i-o-model

根据 Microsoft Learn 文档，Windows 同步 I/O 会使调用线程等待 I/O 完成；异步 I/O 也称 Overlapped I/O，调用线程可以提交请求后继续执行，之后再处理完成结果。Windows I/O 模型还包括 I/O manager、IRP、驱动层次结构、I/O completion port 等机制。

## 4. Windows 模型和本项目 macOS/POSIX 实现的对应关系

### Windows 同步 I/O

- Windows API 思想：`CreateFile` + `ReadFile` / `WriteFile`
- 本项目实现：`open` + `read` + `write`
- 操作系统课程对应：阻塞 I/O、系统调用、用户态/内核态切换

说明：同步阻塞 I/O 中，用户程序调用读取接口后，线程等待内核完成文件读取。本项目通过不同缓冲区大小统计 read 调用次数和吞吐率。

### Windows 内存映射文件

- Windows API 思想：`CreateFileMapping` + `MapViewOfFile`
- 本项目实现：`mmap`
- 操作系统课程对应：虚拟内存、页表、缺页中断、页缓存

说明：内存映射文件把文件内容映射到进程虚拟地址空间。程序访问映射地址时，操作系统根据页表和页缓存完成实际数据访问。

### Windows 异步 / Overlapped I/O

- Windows API 思想：`FILE_FLAG_OVERLAPPED` + `OVERLAPPED` + `ReadFile`
- 本项目实现：POSIX `aio_read`
- 操作系统课程对应：异步 I/O、I/O 请求队列、完成通知

说明：本项目使用 `aio_read` 提交异步读请求，使用 `aio_error` 轮询完成状态，使用 `aio_return` 获取完成字节数。它和 Windows Overlapped I/O 的思想类似，但 API 和内核实现不同。

### Windows IOCP

- Windows API 思想：`CreateIoCompletionPort` + `GetQueuedCompletionStatus`
- 本项目不直接实现，因为 macOS 没有 IOCP。
- 本项目通过 POSIX AIO 模拟异步 I/O 的基本思想。
- 操作系统课程对应：高并发 I/O、完成队列、事件通知、线程调度。

说明：IOCP 是 Windows 上处理大量异步 I/O 完成事件的高效线程模型。本项目是课程设计实验，不复刻 IOCP，只解释它和异步完成通知的关系。

## 5. macOS/POSIX 技术来源

Apple 官方文档：

- Apple Developer: Mapping Files Into Memory  
  https://developer.apple.com/library/archive/documentation/FileManagement/Conceptual/FileSystemAdvancedPT/MappingFilesIntoMemory/MappingFilesIntoMemory.html

本地 man 手册：

- `man open`
- `man read`
- `man write`
- `man close`
- `man fstat`
- `man mmap`
- `man munmap`
- `man aio_read`
- `man aio_error`
- `man aio_return`

说明：在 macOS 终端可以通过上述 man 命令查看系统调用和库函数的参数、返回值、错误码和注意事项。

POSIX AIO 注意事项：

- macOS 支持 POSIX AIO 接口，但不同系统版本和文件系统上的具体实现可能存在差异。
- 本项目中的 POSIX AIO 用于展示异步 I/O 的基本流程，不保证一定比同步 I/O 更快。
- 如果 POSIX AIO 在某些环境中受限，同步阻塞 I/O 和 mmap I/O 仍可正常运行。

## 6. 操作系统课程理论来源说明

本项目覆盖以下操作系统 I/O 章节知识点。

### I/O 控制方式

- 程序查询方式：CPU 主动反复检查设备或请求状态。本项目 POSIX AIO 示例中使用 `aio_error` 轮询完成状态，可作为用户态轮询思想的演示。
- 中断方式：设备完成 I/O 后通知 CPU，减少 CPU 长时间无效等待。异步 I/O 完成通知思想与中断驱动方式在抽象层面相关。
- DMA 方式：由 DMA 控制器在内存和设备之间传输数据，降低 CPU 搬运数据负担。现代文件 I/O 底层可能由内核、驱动、设备控制器和 DMA 协作完成。
- 通道方式：大型机或专用 I/O 处理器承担 I/O 控制工作，进一步减少 CPU 参与。

### 缓冲技术

- 单缓冲：用户程序使用一个缓冲区分批读取。
- 双缓冲：一个缓冲区处理数据时，另一个缓冲区用于 I/O。
- 循环缓冲：多个缓冲区循环使用，提高连续 I/O 的并行度。

本项目同步 I/O 和 POSIX AIO 都使用用户态缓冲区，并通过 4 KB 到 1 MB 的缓冲区大小对比系统调用次数和吞吐率。

### 磁盘调度算法

- FCFS：先来先服务。
- SSTF：最短寻道时间优先。
- SCAN：电梯算法。
- C-SCAN：循环扫描算法。
- LOOK：不走到磁盘边界的 SCAN。
- C-LOOK：不走到磁盘边界的 C-SCAN。

本项目用固定请求序列输出访问顺序、总寻道长度和平均寻道长度。

## 7. 学术诚信说明

- 本项目不是复制 Windows 源码。
- Windows 本身不是公开完整源码。
- 本项目参考 Microsoft 官方文档理解 Windows I/O 模型思想。
- 实际代码基于 macOS 可运行的 POSIX C 接口独立实现。
- 开源或官方资料只作为理论依据和 API 说明，不直接抄袭大段代码。
- 项目代码结构、实验流程、CSV 输出和磁盘调度模拟均为面向课程设计的独立实现。
