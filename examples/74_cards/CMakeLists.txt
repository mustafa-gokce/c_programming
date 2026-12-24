# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(cards LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main main.c src/Card.c ../common/Line.c)
target_include_directories(main PRIVATE ../common)

# tests
enable_testing()
add_executable(test_Card tests/test_Card.c src/Card.c)
target_include_directories(test_Card PRIVATE ../common)
add_test(NAME test_Card COMMAND test_Card)
