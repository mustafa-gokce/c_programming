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
  what stands after a blank line.
- M-104 A command stays on one line when it fits. Otherwise each file has its own line, and the closing `)` stands alone on the last line.

## 2. Start of a project

- M-201 **(tool)** The first command is `cmake_minimum_required(VERSION 3.16)`, then comes `project()`.
- M-202 **(tool)** The project has the name of its folder, without the number: `project(clock LANGUAGES C)` in `24_clock`.
  Without `LANGUAGES C` CMake asks for a C++ compiler too.
- M-203 **(tool)** The language is set with three lines: `CMAKE_C_STANDARD 99`, `CMAKE_C_STANDARD_REQUIRED ON` and `CMAKE_C_EXTENSIONS OFF`.
- M-204 **(tool)** The build type and the optimizer flags come from the command line, never from the file.
- M-205 **(tool)** The flags are those of the command line in the lectures, always this one line:
  `add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)`. No other warning flag stands in a project.
  `tools/build.py` adds the strict warnings of `tools/strict_warnings.cmake` from outside.
- M-206 **(tool)** An option starts with the name of its project: `option(CLOCK_BUILD_TESTS "Build the tests" ON)`.

Every `CMakeLists.txt` starts with this block. Only the name of the project and the last line change:

```cmake
# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(clock LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main main.c Minutes.c)
```

## 3. Targets

- M-301 **(tool)** A program has the name of the file with its `main` function: `main`, `test_Minutes`. The main program of a case study has
  the name of its project: `add_executable(loans main.c src/Loan.c)`. Every other target starts with `${PROJECT_NAME}`.
- M-302 **(tool)** Settings belong to a target, only the flags of M-205 are for the whole folder. Not used are `include_directories`,
  `link_libraries`, `link_directories`, `add_definitions`, `add_compile_definitions` and `add_link_options`.
- M-303 **(tool)** `target_link_libraries` has a keyword and one library on each line. The keyword is `PRIVATE`, or `INTERFACE` for a target
  without files.
- M-304 **(tool)** The files stand in the target. No `file(GLOB)` and no variable for the list.
- M-305 **(tool)** The type of a library is not written, so that `BUILD_SHARED_LIBS` can choose it. `INTERFACE` and `ALIAS` are allowed.
- M-306 Only `.c` files stand in a target. CMake finds the headers by itself.
- M-307 Own headers are found by their relative path. Only a target that uses the tools of `examples/common` names this folder, `PRIVATE`.
- M-308 Blocks that repeat become a function with a comment that says what it does. Two lines for each test are no such block.

## 4. Libraries and tests

- M-401 **(tool)** Nothing is downloaded while CMake runs, so there is no `FetchContent` and no `ExternalProject`.
- M-402 **(tool)** A project that includes `math.h` links the library `m`. Some compilers need it, others work without it by chance.
- M-403 **(tool)** Every file `test_Name.c` is one test program with its own `add_test`.
- M-404 `enable_testing()` stands in the `CMakeLists.txt` of the project, before `add_test`.

The tests follow the program. Another test program repeats the last three lines:

```cmake
# tests
enable_testing()
add_executable(test_Minutes test_Minutes.c Minutes.c)
target_include_directories(test_Minutes PRIVATE ../common)
add_test(NAME test_Minutes COMMAND test_Minutes)
```

## 5. Messages

- M-501 An error message says what is wrong and what to do: `message(FATAL_ERROR "words.txt is missing, start CMake in the folder of the project")`.
- M-502 A message has no full stop at the end.
