# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(lighthouse LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(${PROJECT_NAME}
    main.c
    World.h World.c
    Game.h Game.c
    ../../lectures/048_common/Line.h ../../lectures/048_common/Line.c
)
target_include_directories(${PROJECT_NAME} PRIVATE ../../lectures/048_common)

# tests
enable_testing()
add_executable(test_Game
    test_Game.c
    World.h World.c
    Game.h Game.c
)
target_include_directories(test_Game PRIVATE ../../lectures/048_common)
add_test(NAME test_Game COMMAND test_Game)
