# C99 without extensions
cmake_minimum_required(VERSION 3.16)
project(loans VERSION 1.0.0 LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# warnings that GCC and Clang know, each one is an error
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -pedantic-errors
    -Werror
    -Wconversion
    -Wno-sign-conversion
    -Wshadow
    -Wvla
    -Wstrict-prototypes
    -Wold-style-definition
    -Wfloat-equal
    -Wundef
    -Wredundant-decls
    -Wwrite-strings
    -Wpointer-arith
    -Wcast-qual
    -Wcast-align
    -Wformat=2
    -Wdisabled-optimization
    -Wmissing-include-dirs
    -Wno-missing-field-initializers
)

# warnings that only GCC knows
if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_options(
        -Wlogical-op
        -Wjump-misses-init
        -Wduplicated-cond
        -Wduplicated-branches
        -Wshift-overflow=2
        -Walloc-zero
        -Walloca
    )
endif()

# optimizer, the build type comes from the command line
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-g -O0)
elseif (CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(-O2)
endif()

# library with the code that the program and the tests share
add_library(${PROJECT_NAME}_lib
    include/Settings.h
    include/Loan.h src/Loan.c
    include/List.h src/List.c
    include/Store.h src/Store.c
    include/Command.h src/Command.c
    ../../lectures/048_common/Line.h ../../lectures/048_common/Line.c
    ../../lectures/048_common/Number.h ../../lectures/048_common/Number.c
    ../../lectures/048_common/Words.h ../../lectures/048_common/Words.c
)
target_include_directories(${PROJECT_NAME}_lib PRIVATE ../../lectures/048_common)

# program
add_executable(${PROJECT_NAME} main.c)
target_include_directories(${PROJECT_NAME} PRIVATE ../../lectures/048_common)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
)

# function to add one test
function(add_unit_test name)
    add_executable(${PROJECT_NAME}_${name} tests/${name}.c)
    target_include_directories(${PROJECT_NAME}_${name} PRIVATE ../../lectures/048_common)
    target_link_libraries(${PROJECT_NAME}_${name} PRIVATE
        ${PROJECT_NAME}_lib
    )
    add_test(NAME ${PROJECT_NAME}_${name} COMMAND ${PROJECT_NAME}_${name})
endfunction()

# tests
enable_testing()
add_unit_test(test_Loan)
add_unit_test(test_List)
add_unit_test(test_Store)
add_unit_test(test_Command)

# test that compiles List.c itself, so it is not linked to the library
add_executable(${PROJECT_NAME}_test_NoMemory tests/test_NoMemory.c)
target_include_directories(${PROJECT_NAME}_test_NoMemory PRIVATE ../../lectures/048_common)
add_test(NAME ${PROJECT_NAME}_test_NoMemory COMMAND ${PROJECT_NAME}_test_NoMemory)

# show what was configured
message(STATUS ">>> PROJECT_NAME : ${PROJECT_NAME}")
message(STATUS ">>> PROJECT_VERSION : ${PROJECT_VERSION}")
