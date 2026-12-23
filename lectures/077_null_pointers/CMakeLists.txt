# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(find LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Values.h Values.c
)

# tests
enable_testing()
add_executable(test_Values
    test_Values.c
    Values.h Values.c
)
target_include_directories(test_Values PRIVATE ../048_common)
add_test(NAME test_Values COMMAND test_Values)
