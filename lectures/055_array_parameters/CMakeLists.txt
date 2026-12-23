# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(sums LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Rain.h Rain.c
)

# tests
enable_testing()
add_executable(test_Rain
    test_Rain.c
    Rain.h Rain.c
)
target_include_directories(test_Rain PRIVATE ../048_common)
add_test(NAME test_Rain COMMAND test_Rain)
