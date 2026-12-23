# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(lockers LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# tests
enable_testing()
add_executable(test_Lockers
    test_Lockers.c
    Lockers.h Lockers.c
)
target_include_directories(test_Lockers PRIVATE ../048_common)
add_test(NAME test_Lockers COMMAND test_Lockers)
