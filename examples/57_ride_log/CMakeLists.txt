# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(ride_log LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main main.c)

# the program that adds up the rides
add_executable(sum sum.c ../common/Line.c ../common/Number.c)
target_include_directories(sum PRIVATE ../common)
