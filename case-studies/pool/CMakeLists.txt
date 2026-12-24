# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(pool LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(pool main.c src/Pool.c)
