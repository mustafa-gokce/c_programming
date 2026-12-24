# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(length LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# tests
enable_testing()
add_executable(test_Length
    test_Length.c
    Length.h Length.c
)
target_include_directories(test_Length PRIVATE ../048_common)
add_test(NAME test_Length COMMAND test_Length)
