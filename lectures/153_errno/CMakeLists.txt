# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(error_codes LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Decimal.h Decimal.c
    ../048_common/Line.h ../048_common/Line.c
)
target_include_directories(main PRIVATE ../048_common)

# tests
enable_testing()
add_executable(test_Decimal
    test_Decimal.c
    Decimal.h Decimal.c
)
target_include_directories(test_Decimal PRIVATE ../048_common)
add_test(NAME test_Decimal COMMAND test_Decimal)
