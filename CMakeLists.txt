cmake_minimum_required(VERSION 4.4)
project(LABA3 C)

set(CMAKE_C_STANDARD 11)

add_executable(LABA3 main.c
        stack.c
        stack.h
        sequence.h
        sequence.c
        sort.h
        sort.c
        storage.h
        storage.c
)
add_executable(benchmark
        benchmark.c
        stack.c
        sequence.c
        sort.c
)