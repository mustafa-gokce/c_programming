# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(string_functions LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    LogLine.h LogLine.c
)

# tests
enable_testing()
add_executable(test_LogLine
    test_LogLine.c
    LogLine.h LogLine.c
)
target_include_directories(test_LogLine PRIVATE ../048_common)
add_test(NAME test_LogLine COMMAND test_LogLine)
