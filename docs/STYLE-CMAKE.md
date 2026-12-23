# CMake style

How the CMake files of this course are written. They work with CMake 3.16 and newer. `python3 tools/check_style.py` checks the rules that
are marked **(tool)** and prints file, line and rule. It finds the usual mistakes, not every one, so the files are read too. `--fix` repairs the layout.

A lecture sometimes has to show what a rule forbids. Then `style-exceptions.txt` names the file or folder, the rule and the reason.

## 1. Layout

- M-101 **(tool)** Four spaces for each level. Commands are in lower case. `if (`, `elseif (`, `foreach (` and `while (` have a blank before
  the bracket, all other commands do not. `else()` and `endif()` are empty. There is never more than one blank line, and no blank at the end
  of a line.
- M-102 **(tool)** Lines end with LF, and the last line ends too.
- M-103 **(tool)** Every block starts with one comment line. It starts in lower case, has no full stop and says what the block does. A block is
  what stands after a blank line. No line of `#` signs and no heading in capitals, only the banner of M-601. Wrong: `# LIBRARY`. The same
  block has the same line in every project: `# library with the code that the program and the tests share`.
- M-104 **(tool)** A target with one source stands on one line. With more sources each one has its own line, together with its header (M-306), and the
  closing `)` stands alone on the last line. The same holds for a list of libraries.

## 2. Start of a project

- M-201 **(tool)** The first command is `cmake_minimum_required(VERSION 3.16)`, then comes `project()`.
- M-202 **(tool)** The project has the name of its program, in lower case with `_` between the words: `project(clock LANGUAGES C)`. The folder
  around it has the number and the subject of the lecture.
  Without `LANGUAGES C` CMake asks for a C++ compiler too.
- M-203 **(tool)** The language is set with three lines: `CMAKE_C_STANDARD 99`, `CMAKE_C_STANDARD_REQUIRED ON` and `CMAKE_C_EXTENSIONS OFF`.
- M-204 **(tool)** The build type comes from the command line, the file never sets `CMAKE_BUILD_TYPE`. A larger project has the flags of each type (M-602).
  A small example has none: it is built without a type, and `-g` is always there for gdb (L067).
- M-205 **(tool)** There are two lists of warnings and no third one. A small example has the flags of the command line in the lectures, because each of them
  was explained there: `add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)`. A larger project, one with the folder
  `include/`, has the strict list of `tools/strict_warnings.cmake` in its own file, each warning as an error.
  `tools/build.py` adds the strict list to the small examples from outside.
- M-206 **(tool)** An option is only for programs and tests, and starts with the name of its project: `option(CLOCK_BUILD_TESTS "Build the tests" ON)`,
  `option(CLOCK_BUILD_DEMO "Build the demo" OFF)`. Wrong: `option(CLOCK_LET_DISPLAY ...)`

The `CMakeLists.txt` of a small example starts with this block. Only the name of the project and the files change:

```cmake
# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(clock LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main
    main.c
    Minutes.h Minutes.c
)
```

## 3. Targets

- M-301 **(tool)** A target starts with the name of its project: `${PROJECT_NAME}`, `${PROJECT_NAME}_lib`, `${PROJECT_NAME}_test_Loan`. Only the programs of a small
  example are called like the file with their `main` function, `main` and `test_Minutes`, because the learner then types the same command in every lecture.
- M-302 **(tool)** Settings belong to a target, only the flags of M-205 are for the whole folder. Not used are `include_directories`,
  `link_libraries`, `link_directories`, `add_definitions`, `add_compile_definitions` and `add_link_options`.
- M-303 **(tool)** `target_link_libraries` has a keyword and one library on each line. The keyword is `PRIVATE`, or `INTERFACE` for a target
  without files.
- M-304 **(tool)** The files stand in the target. No `file(GLOB)` and no variable for the list.
- M-305 **(tool)** The type of a library is not written, so that `BUILD_SHARED_LIBS` can choose it. `INTERFACE` and `ALIAS` are allowed.
- M-306 **(tool)** The header stands on the line of its source: `include/Loan.h src/Loan.c`. A header without a source, such as `include/Settings.h`, has a
  line of its own. The order is: settings, then from the bottom to the top, `Loan`, `List`, `Store`, `Command`. A new pair goes to the end.
- M-307 Own headers are found by their relative path. Only a target that uses the tools of `lectures/048_common` names this folder, `PRIVATE`.
- M-308 **(tool)** What repeats is a function with a comment that says what it does. From the second test program on `add_unit_test` adds each one,
  and in a larger project it does so from the first one on (from L107 on). In a larger project no
  source stands in two targets: a library has them, and the program and the tests are linked to it.

## 4. Libraries and tests

- M-401 **(tool)** Nothing is downloaded while CMake runs, so there is no `FetchContent` and no `ExternalProject`.
- M-402 **(tool)** A project that includes `math.h` links the library `m`. Some compilers need it, others work without it by chance.
- M-403 **(tool)** Every file `test_Name.c` is one test program with its own `add_test`.
- M-404 `enable_testing()` stands in the `CMakeLists.txt` of the project, before `add_test`.

The test of a small example follows the program:

```cmake
# tests
enable_testing()
add_executable(test_Minutes
    test_Minutes.c
    Minutes.h Minutes.c
)
target_include_directories(test_Minutes PRIVATE ../048_common)
add_test(NAME test_Minutes COMMAND test_Minutes)
```

## 5. Messages

- M-501 An error message says what is wrong and what to do: `message(FATAL_ERROR "words.txt is missing, start CMake in the folder of the project")`.
- M-502 A message has no full stop at the end.

## 6. Larger projects

A larger project has the folder `include/`: the case studies from L106 on and `161_new_project`.

- M-601 What a person sets comes first, then the banner, then the rest. A project that has nothing to set needs no banner. It is one line,
  `# DO NOT EDIT BELOW #`, between two lines of `#` signs of the same length.
- M-602 **(tool)** The optimizer follows the build type: `-g -O0` for `Debug` and `-O2` for `Release`. Who wants to use gdb or a sanitizer types
  `-DCMAKE_BUILD_TYPE=Debug`.
- M-603 **(tool)** A feature is a switch, `set(LET_DISPLAY ON)`. Values reach the code only through the target `${PROJECT_NAME}_settings`.
  Wrong: `target_compile_definitions(${PROJECT_NAME} PRIVATE LIMIT=8)`
- M-604 **(tool)** The file ends with two status lines, the name and the version of the project.

The flags stand above the targets, because `add_compile_options` works only for what comes below it:

```cmake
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
    ...
)

# warnings that only GCC knows
if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_options(
        -Wlogical-op
        ...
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
    ../../lectures/048_common/Line.h ../../lectures/048_common/Line.c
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

# show what was configured
message(STATUS ">>> PROJECT_NAME : ${PROJECT_NAME}")
message(STATUS ">>> PROJECT_VERSION : ${PROJECT_VERSION}")
```
