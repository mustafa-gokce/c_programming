# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(assertions LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Discount.h Discount.c
    ../048_common/Number.h ../048_common/Number.c
)
target_include_directories(main PRIVATE ../048_common)

# tests
enable_testing()
add_executable(test_Discount
    test_Discount.c
    Discount.h Discount.c
)
target_include_directories(test_Discount PRIVATE ../048_common)
add_test(NAME test_Discount COMMAND test_Discount)
