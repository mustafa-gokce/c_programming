# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(cipher LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Cipher.h Cipher.c
    ../048_common/Line.h ../048_common/Line.c
)
target_include_directories(main PRIVATE ../048_common)

# tests
enable_testing()
add_executable(test_Cipher
    test_Cipher.c
    Cipher.h Cipher.c
)
target_include_directories(test_Cipher PRIVATE ../048_common)
add_test(NAME test_Cipher COMMAND test_Cipher)
