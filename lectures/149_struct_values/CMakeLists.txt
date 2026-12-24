# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(struct_values LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Meeting.h Meeting.c
)

# tests
enable_testing()
add_executable(test_Meeting
    test_Meeting.c
    Meeting.h Meeting.c
)
target_include_directories(test_Meeting PRIVATE ../048_common)
add_test(NAME test_Meeting COMMAND test_Meeting)
