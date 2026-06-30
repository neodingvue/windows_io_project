# Windows 打开与编码说明

## 1. 推荐打开方式

本项目所有源码和 Markdown 文档均按 UTF-8 编码保存。

在 Windows 电脑上建议使用以下工具打开：

1. VS Code
2. Typora
3. Obsidian
4. JetBrains CLion
5. 新版 Windows 记事本

如果出现中文乱码，请在编辑器中手动选择：

```text
Encoding / 编码 -> UTF-8
```

不建议使用很旧版本的记事本或默认按 GBK/ANSI 打开的编辑器查看 Markdown 文件。

## 2. 为什么打包目录里有 docs 文件夹

原项目中有一些中文文件名，例如：

```text
目录.md
从零理解本项目.md
答辩扣字眼问题标准版.md
项目详细说明文档.md
```

部分老旧 Windows 解压工具可能会把 ZIP 中的中文文件名显示成乱码。

为避免这个问题，发布包中的 `docs/` 目录会额外放一份英文文件名的文档副本，例如：

```text
docs/CONTENTS.md
docs/BEGINNER_GUIDE.md
docs/DEFENSE_STRICT.md
docs/PROJECT_DETAILS.md
```

这些文件内容仍然是中文，只是文件名改成英文，方便 Windows 解压和查找。

## 3. 编译运行说明

本项目代码使用 macOS/POSIX 文件 I/O 接口，包括：

```text
open
read
write
close
fstat
mmap
aio_read
aio_error
aio_return
```

因此它不是 Windows API 原生项目，不能直接在普通 Windows C 编译器下当作 Windows 程序编译。

推荐运行环境：

1. macOS + CLion + CMake。
2. Linux/WSL 环境中按 POSIX 项目尝试构建。

如果只是查看课程设计文档、源码和实验思路，Windows 电脑可以直接解压阅读。

## 4. 终端构建命令

在 macOS 或 POSIX 环境中：

```bash
cd os_io_project
cmake -S . -B build
cmake --build build
./build/os_io_project
```

首次运行建议选择菜单 1 生成测试文件。

## 5. 文件说明

常用入口：

```text
README.md                    项目快速说明
WINDOWS_README_UTF8.md        Windows 打开和编码说明
docs/PROJECT_DETAILS.md       项目详细说明
docs/BEGINNER_GUIDE.md        从零理解项目
docs/DEFENSE_STRICT.md        答辩严谨说法
src/                          C 源码
include/                      C 头文件
result/                       示例结果 CSV
```
