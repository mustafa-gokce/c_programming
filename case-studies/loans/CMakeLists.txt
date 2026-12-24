# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(loans LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(
    loans
    main.c
    src/Command.c
    src/List.c
    src/Loan.c
    src/Store.c
    ../../examples/common/Line.c
    ../../examples/common/Number.c
    ../../examples/common/Words.c
)
target_include_directories(loans PRIVATE ../../examples/common)

# tests
enable_testing()
add_executable(test_Loan tests/test_Loan.c src/Loan.c)
target_include_directories(test_Loan PRIVATE ../../examples/common)
add_test(NAME test_Loan COMMAND test_Loan)
add_executable(test_List tests/test_List.c src/List.c)
target_include_directories(test_List PRIVATE ../../examples/common)
add_test(NAME test_List COMMAND test_List)
add_executable(test_NoMemory tests/test_NoMemory.c)
target_include_directories(test_NoMemory PRIVATE ../../examples/common)
add_test(NAME test_NoMemory COMMAND test_NoMemory)
add_executable(
    test_Command
    tests/test_Command.c
    src/Command.c
    src/List.c
    src/Loan.c
    src/Store.c
    ../../examples/common/Line.c
    ../../examples/common/Number.c
    ../../examples/common/Words.c
)
target_include_directories(test_Command PRIVATE ../../examples/common)
add_test(NAME test_Command COMMAND test_Command)
add_executable(
    test_Store
    tests/test_Store.c
    src/List.c
    src/Loan.c
    src/Store.c
    ../../examples/common/Line.c
)
target_include_directories(test_Store PRIVATE ../../examples/common)
add_test(NAME test_Store COMMAND test_Store)
