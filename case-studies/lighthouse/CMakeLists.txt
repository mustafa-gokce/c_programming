# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(lighthouse LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(lighthouse
    main.c
    Game.c
    Save.c
    World.c
    ../../examples/common/Line.c
    ../../examples/common/Number.c
    ../../examples/common/Words.c
)
target_include_directories(lighthouse PRIVATE ../../examples/common)

# tests
enable_testing()
add_executable(test_Game test_Game.c Game.c World.c)
target_include_directories(test_Game PRIVATE ../../examples/common)
add_test(NAME test_Game COMMAND test_Game)
add_executable(test_Save
    test_Save.c
    Save.c
    World.c
    ../../examples/common/Line.c
    ../../examples/common/Number.c
    ../../examples/common/Words.c
)
target_include_directories(test_Save PRIVATE ../../examples/common)
add_test(NAME test_Save COMMAND test_Save)
