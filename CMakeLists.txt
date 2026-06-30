cmake_minimum_required(VERSION 4.1)
project(windows_io C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(windows_io
        os_io_project/src/main.c
        os_io_project/src/timer.c
        os_io_project/src/file_generator.c
        os_io_project/src/sync_io.c
        os_io_project/src/mmap_io.c
        os_io_project/src/aio_io.c
        os_io_project/src/disk_schedule.c
        os_io_project/src/result_writer.c)

target_include_directories(windows_io PRIVATE os_io_project/include)

if (APPLE)
    target_compile_definitions(windows_io PRIVATE _DARWIN_C_SOURCE)
endif ()

target_compile_options(windows_io PRIVATE
        -Wall
        -Wextra
        -Wpedantic)
