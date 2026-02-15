cmake_minimum_required(VERSION 4.1)
project(IntArrayList C)

set(CMAKE_C_STANDARD 11)

add_executable(IntArrayList main.c
        int_array_list.c
        int_array_list.h)
