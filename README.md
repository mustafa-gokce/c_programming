# C Programming: Beginner's Guide

C from the first program to pointers, dynamic memory and files: the code of the course, one tag for each lecture.

## Get the code

1. Clone it: `git clone https://github.com/mustafa-gokce/c_programming.git`
2. Every lecture with code has a tag. `git checkout L005` shows the code as it is at the end of lecture 5, `git checkout main` brings you back.

## What is where

| Folder | Content |
|---|---|
| `lectures/` | small examples, one folder each; `048_common/` holds the tools that several of them use |
| `case-studies/` | larger programs that grow over several lectures, one folder each |
| `docs/` | the style of the C and the CMake files |
| `tools/` | scripts that build and check everything |

## Build one example

You need CMake 3.16 or newer and a compiler for C99: GCC 9 or newer, Clang, or MinGW-w64 on Windows.
Every folder in `case-studies/` and in `lectures/` is a complete CMake project, only `lectures/048_common/` is none: it holds tools that several of them use.

1. `cmake -S lectures/<name> -B build/<name>`
2. `cmake --build build/<name>`
3. Run its tests: `cd build/<name>` and `ctest --output-on-failure`

On Windows the commands are the same with WinLibs, a MinGW-w64 package that has GCC, CMake and Ninja inside. In PowerShell type `cd` and `ctest` as two lines.

## Build and check everything

1. Build and test every project with strict warnings: `python3 tools/build.py`
2. Choose a compiler: `python3 tools/build.py --compiler clang-18`
3. Check the style: `python3 tools/check_style.py`, and let it repair the layout: `python3 tools/check_style.py --fix`
4. Look for mistakes that the compiler does not see: `python3 tools/run_cppcheck.py`

GitHub builds every change with the oldest and the newest GCC, with Clang, with the sanitizers and with MinGW.
On a Windows computer it builds everything with WinLibs and types the usual commands in PowerShell. The Actions page of the repository shows the results.

## License

0BSD, see [LICENSE](LICENSE). You may use the code for everything, also in commercial programs, without naming the source.
