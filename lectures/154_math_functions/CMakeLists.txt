# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(math_functions LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Measure.h Measure.c
)
target_link_libraries(main PRIVATE
    m
)

# tests
enable_testing()
add_executable(test_Measure
    test_Measure.c
    Measure.h Measure.c
)
target_include_directories(test_Measure PRIVATE ../048_common)
target_link_libraries(test_Measure PRIVATE
    m
)
add_test(NAME test_Measure COMMAND test_Measure)
