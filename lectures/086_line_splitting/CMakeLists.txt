# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(cut_words LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# tests
enable_testing()
add_executable(test_Words
    test_Words.c
    ../048_common/Words.h ../048_common/Words.c
)
target_include_directories(test_Words PRIVATE ../048_common)
add_test(NAME test_Words COMMAND test_Words)
