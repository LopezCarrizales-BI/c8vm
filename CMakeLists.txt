cmake_minimum_required(VERSION 3.20)
project(c8vm VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(chip8_core STATIC
        src/chip8.c
        include/chip8.h
)
target_include_directories(chip8_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(c8vm src/main.c
        tests/test_unit.c
        tests/test_roms.c)
target_link_libraries(c8vm PRIVATE chip8_core)

if (MSVC)
    target_compile_options(chip8_core PRIVATE /W4)
    target_compile_options(c8vm PRIVATE /W4)
else()
    set(C8VM_WARNINGS -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    target_compile_options(chip8_core PRIVATE ${C8VM_WARNINGS})
    target_compile_options(c8vm PRIVATE ${C8VM_WARNINGS})
endif()

enable_testing()
add_subdirectory(tests)
