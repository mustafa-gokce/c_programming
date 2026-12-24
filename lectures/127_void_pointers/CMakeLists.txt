# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(exchange LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# tests
enable_testing()
add_executable(test_Exchange
    test_Exchange.c
    Exchange.h Exchange.c
)
target_include_directories(test_Exchange PRIVATE ../048_common)
add_test(NAME test_Exchange COMMAND test_Exchange)
