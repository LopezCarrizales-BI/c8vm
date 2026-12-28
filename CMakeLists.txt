cmake_minimum_required(VERSION 4.5)
project(CHIP_8 C)

set(CMAKE_C_STANDARD 11)

add_executable(CHIP_8 main.c
        chip8.h
        chip8.c)
