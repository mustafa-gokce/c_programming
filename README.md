# C Programming: Beginner's Guide

This repository has the code of the course C Programming: Beginner's Guide. It goes from a first program to functions,
tests, arrays, strings, pointers, dynamic memory, files and larger programs, all in C99. Every lecture has a tag, so
you can see the code as it is at the end of that lecture. You can also use the programs without the videos.

## Get the code

```
git clone https://github.com/mustafa-gokce/c_programming.git course-code
cd course-code
```

The last word of the first line names the folder of the copy. In the course you write your own programs in a folder
`c_programming`, and `course-code` keeps the two apart.

On Ubuntu you install Git with `sudo apt install git`, for Windows there is an installer on git-scm.com. Without Git you can download a ZIP file with the newest state
from the page of the repository on GitHub, under the button "Code". The ZIP file has no tags.

## What is where

| Folder | Content |
|---|---|
| `lectures/` | small programs, one folder each |
| `case-studies/` | larger programs that grow over several lectures: a text adventure, a loan list, a memory pool |
| `docs/` | the style of the C and the CMake files |
| `tools/` | scripts that build and check everything |

The number in front of a folder in `lectures/` is the lecture in which the program begins: `051_arrays` begins in
lecture 51. Not every lecture adds a folder. `lectures/048_common/` holds tools that several programs use, for example
the test header `testing.h`. It is not a program of its own.

## Run one program

You need a C99 compiler. On Ubuntu, `sudo apt install gcc cmake make` installs what this part and the next one use.
On Windows, the package WinLibs from winlibs.com brings GCC and CMake: unpack it and add its folder `bin` to the Path.
You need CMake 3.16 or newer. `gcc --version` and `cmake --version` show what you have.

The first program stands in `lectures/005_first_program`. Start in the top folder of the copy:

```
cd lectures/005_first_program
gcc -std=c99 main.c -o main
./main
```

It prints:

```
Hello, C!
```

Type `cd ../..` to get back to the top folder.

## Build with CMake and run the tests

Every folder in `lectures/` and `case-studies/`, except `lectures/048_common/`, is a complete CMake project. A folder
with tests runs them with `ctest`:

```
cd lectures/072_regression_test
cmake -S . -B build
cmake --build build
./build/main
cd build
ctest --output-on-failure
```

The program prints `Warmest: -3`. The output of `ctest` says that 100% of the tests passed.

Type `cd ../../..` to get back to the top folder.

The `README.md` of a folder lists its commands and the name of its program. Some folders also have a file that is wrong
on purpose, to show a mistake. Its `README.md` says so.

## See the code of a lecture

The tag of a lecture is `L` and its number with three digits, for example `L009` for lecture 9. In the top folder:

```
git checkout L009
git diff L008 L009
git checkout main
```

The first command shows the files as they are at the end of lecture 9. Git then says that you are in a "detached HEAD"
state, which is normal when you look at a tag. The second command shows what lecture 9 changed; press `q` to leave a
long output. The third command brings you back to the newest state.

## Build and check everything

You only need this when you want to check the whole repository. These commands are for Ubuntu, they need Python 3.
Type them in the top folder.

Build every project with strict warnings as errors and run its tests:

```
python3 tools/build.py
```

The option `--compiler` takes another compiler, for example `python3 tools/build.py --compiler clang-18`.

Check the style of the C and CMake files. This needs `clang-format-18`:

```
python3 tools/check_style.py
```

`python3 tools/check_style.py --fix` repairs the layout. The rules stand in `docs/STYLE-C.md` and
`docs/STYLE-CMAKE.md`.

Look for mistakes that the compiler does not see. This needs cppcheck 2.22. The first two commands install a C++ compiler and
build cppcheck in the folder `.local` of your home folder, the third one runs the check:

```
sudo apt install g++
bash tools/install_cppcheck.sh
CPPCHECK="$HOME/.local/cppcheck-2.22.0/bin/cppcheck" python3 tools/run_cppcheck.py
```

It also reads the `build` folders that you made inside `lectures/` or `case-studies/`, and reports findings in the
files of CMake there. Delete these folders before you run it.

The workflow of the repository builds and tests the programs on Ubuntu with GCC, Clang and the sanitizers, and on
Windows with the GCC of WinLibs. With MinGW on Ubuntu it only builds them. It also checks the style and runs cppcheck.
The Actions page of the repository on GitHub shows the results.

## License

0BSD, see [LICENSE](LICENSE). You may use the code for everything, also in commercial programs, without naming the
source.
