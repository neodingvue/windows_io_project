cmake_minimum_required(VERSION 3.20)
project(os_io_project C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(os_io_project
        src/main.c
        src/timer.c
        src/file_generator.c
        src/sync_io.c
        src/mmap_io.c
        src/aio_io.c
        src/disk_schedule.c
        src/result_writer.c)

target_include_directories(os_io_project PRIVATE include)

if (APPLE)
    target_compile_definitions(os_io_project PRIVATE _DARWIN_C_SOURCE)
endif ()

target_compile_options(os_io_project PRIVATE
        -Wall
        -Wextra
        -Wpedantic)
