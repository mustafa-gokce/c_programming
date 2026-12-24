# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(sort LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Compare.h Compare.c
)

# tests
enable_testing()
add_executable(test_Compare
    test_Compare.c
    Compare.h Compare.c
)
target_include_directories(test_Compare PRIVATE ../048_common)
add_test(NAME test_Compare COMMAND test_Compare)
