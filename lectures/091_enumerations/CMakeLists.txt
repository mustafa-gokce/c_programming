# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(directions LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Direction.h Direction.c
)

# tests
enable_testing()
add_executable(test_Direction
    test_Direction.c
    Direction.h Direction.c
)
target_include_directories(test_Direction PRIVATE ../048_common)
add_test(NAME test_Direction COMMAND test_Direction)
