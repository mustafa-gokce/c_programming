# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(ride_log LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main main.c)

# program that adds up the rides
add_executable(sum
    sum.c
    ../048_common/Line.h ../048_common/Line.c
    ../048_common/Number.h ../048_common/Number.c
)
target_include_directories(sum PRIVATE ../048_common)
