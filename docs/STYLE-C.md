# C style

How the C code of this course is written. It is plain C99. `python3 tools/check_style.py` checks the rules that are marked **(tool)**
and prints file, line and rule. It finds the usual mistakes, not every one, so the code is read too. `--fix` repairs the layout.

A lecture sometimes has to show what a rule forbids. Then `style-exceptions.txt` names the file or folder, the rule and the reason. One line
there also frees a range of examples that are older than a rule: `examples/01-24/ C-611 names for numbers come in L046`.

## When a rule starts

The course teaches the rules one after the other, so the programs of the first sections do not follow all of them yet.

| From | Rules |
|---|---|
| section 1 | layout, names of files, `int main(void)`, `return 0;`, headers in sorted order |
| L008 | a start value for every variable, one declaration for each line |
| L015 | `const` for a value that stays, comments; before that a function has no blank line inside, so it needs none |
| L020 | checks come first, `return 1;` after an error, errors go to `stderr` |
| L025 | `++number` |
| L033 | a value parameter is `const` in the definition |
| L037 | declare first, define after `main`, a block comment above the declaration |
| L039 | own headers and sources, `Minutes.h` and `Minutes.c`; the guard follows in L042 |
| L041 | `static` for functions of one file |
| L045 | a test ends with `return testResult();`, from L048 on with `testing.h` |
| L046 | a `#define` for every number that needs a name |
| L055 | a test is a function `testName` with its sentence; an array goes to a function with its count |
| L080 | a result comes back through a pointer, the answer says whether it worked; before that -1 says "none" |
| L093 | a table for the whole program with `extern` |
| L106 | the folders `include`, `src` and `tests` for programs of many files |

The examples stand in the order of the lectures. An early example that a later lecture
opens again follows the rules of that lecture.

## 1. Layout

- C-101 **(tool)** A file is exactly what clang-format 18 makes of it with `.clang-format`: four spaces, 100 columns, one argument for each
  line when a call does not fit, `*` at the name (`const char *text`). The `{` of a function, a struct and a union has its own line,
  every other `{` stands at the end of its line.
- C-102 **(tool)** Lines end with LF, and the last line ends too.
- C-103 One blank line between two parts, never two.

## 2. Files

- C-201 **(tool)** Every project has its own folder with a `CMakeLists.txt`: `examples/NN_name` or `case-studies/name`. The name is in
  lower case with `_` between the words. In a small example all files lie beside `main.c`. A larger program has the folders `include/`,
  `src/` and `tests/`, and only files with a `main` function lie beside them: `loans`, `pool` and `74_cards`. The `lighthouse` is flat.
  A project uses no file of another project. The one folder for all of them is `examples/common`, with the tools that the learners write.
- C-202 **(tool)** Every header that declares a function has a source with the same name: `WordList.h` and `WordList.c`.
- C-203 **(tool)** Headers and sources are named after their subject: `WordList.h`. The test of `WordList.c` is `test_WordList.c`.
  Other files with a `main` function are in lower case: `main.c`. The only endings are `.h` and `.c`.
- C-204 **(tool)** The include guard is `PROJECT_NAME_FILE_NAME_H`: `COUNTER_WORD_LIST_H` for `WordList.h` in `01_counter`. No `#pragma once`.
- C-205 **(tool)** A source file starts with its own header and a blank line.
- C-206 **(tool)** Then come the standard library and the own headers, with a blank line between the two groups. Each group is sorted.
- C-207 **(tool)** Own headers are included with their relative path: `#include "WordList.h"` in a small example,
  `#include "../include/WordList.h"` with folders. A header of `examples/common` is included with its name alone, because the build names
  this folder: `#include "testing.h"`.
- C-208 **(tool)** Write `#if defined(NAME)`, not `#ifdef`. `#ifndef` is only for the guard and for a name that gets a value when it has
  none: `#ifndef LIST_REALLOC`, and on the next line `#define LIST_REALLOC realloc`.
- C-209 **(tool)** No comment before the guard or the first include.
- C-210 **(tool)** Only headers of the C99 standard library are used. Code that is only for one system is in `src/posix/` or
  `src/windows/`. CMake chooses the file.
- C-211 **(tool)** A program writes `int main(int argc, char *argv[])`, or `int main(void)` when it takes no arguments.
- C-212 **(tool)** A program first declares its functions, each with a comment. Then comes `main`, then the other functions in the same
  order. `main` needs no declaration. In a test file the tests stand above `main`.

## 3. Declarations

- C-301 **(tool)** A header declares, the source defines. A header holds no function body, and no variable but the one of C-303.
  Only the test header does (T-101).
- C-302 **(tool)** A function that only one file uses is `static`: every function that is not in the header, and every
  function of a program but `main`.
- C-303 **(tool)** A variable outside the functions is rare. It is `static`, or it is a table for the whole program: the header declares it
  with `extern` and its size, `extern struct Machine machines[MACHINE_COUNT];`, and the source of this header defines it once.
- C-304 **(tool)** A function without parameters has `(void)`. `()` would switch off the check of the arguments.
- C-305 **(tool)** A pointer itself is never `const`: `const char *text`, not `const char *const text`.
- C-306 A pointer to something that the function only reads points to `const`: `const char *text`.
- C-307 Numbers and enums are passed by value, a struct through a pointer. A value parameter is `const` in the
  definition, unless the function changes it; the declaration has no `const`: `int getMinutes(int hour);`.
  The small functions of the test header are written without it.
- C-308 An array goes to a function together with its length: `int getSum(const int values[], int count)`. From the pointers on (L081) a text is
  `const char *text`.
- C-309 **(tool)** Every function but `main` has a block comment above its first declaration.

## 4. Structs, enums and memory

- C-401 **(tool)** Write `struct WordList` and `enum ColorType` everywhere. `typedef` is only for the type of a function:
  `typedef int (*CompareFunction)(int first, int second);`.
- C-402 **(tool)** Every member of a struct or union has a short comment at the end of its line.
- C-403 **(tool)** The name of an enum ends in `Type`. Its values start with the rest of the name, and the first one is 0. It is
  `COLOR_UNKNOWN` when a value can be missing. Results of a function start with the good one, `WALK_DONE`. An enum that counts the
  lines of a table starts with the first line and ends with `DIRECTION_COUNT`.
- C-404 **(tool)** The result of `malloc`, `calloc`, `realloc` and `fopen` is kept in a variable and compared with `NULL` at once.
- C-405 **(tool)** New memory needs no cast, and its size comes from the variable: `malloc(count * sizeof(*numbers))`.
- C-406 **(tool)** The result of `realloc` goes into a new variable. The old memory is still there when `realloc` fails.
- C-407 **(tool)** The comment of a function that returns a pointer without `const` says to whom the memory belongs: `The caller frees it.`
- C-408 **(tool)** A header with `createName` has `destroyName` too.
- C-409 All memory is freed once and every file is closed, also when a function leaves early. A pointer that is used again after `free` gets
  `NULL` first. The tests run with the address sanitizer, which finds what they forgot to free.

```c
// the list keeps its old memory when there is no new one
int *numbers = realloc(list->numbers, capacity * sizeof(*numbers));
if (numbers == NULL) {
    return false;
}
```

## 5. Comments

- C-501 **(tool)** A block comment has `/*` and `*/` on their own lines and one complete sentence on each line between them.
- C-502 **(tool)** A `//` comment has one line. It is short, starts in lower case and has no full stop.
- C-503 **(tool)** A `//` comment stands at the start of a block or after a blank line, directly above the code it describes.
- C-504 **(tool)** No `TODO` and no `FIXME`.
- C-505 **(tool)** Warnings of tools are repaired in the code, not switched off. A single `// NOLINT` is allowed.
- C-506 **(tool)** Every block of a function starts with a comment that says what the block does. A block is what stands after a
  blank line. The first block of a very short function needs none.
- C-507 The comment of a function starts with a verb: `Get ...`, `Set ...`, `Add ...`, `Print ...`.
- C-508 `// NOTE: ` marks a real trap. It is rare.

## 6. Function bodies

- C-601 **(tool)** Decimal numbers have no `U` at the end, only a number that is shifted has one: `1U << position`. Hex digits are upper case: `0xFF`.
- C-602 **(tool)** `(void) name;` is only for a parameter that is not needed, never for the result of a function.
- C-603 **(tool)** Write `++index`, not `index++` and not `index += 1`.
- C-604 **(tool)** Every variable gets its first value where it is declared: `struct WordList wordList = {0};`.
- C-605 **(tool)** The length of an array is a constant, never a variable. No `alloca`.
- C-606 **(tool)** Checks come first and leave the function early. There is no `else` after them.
- C-607 Every local value that does not change is `const`.
- C-608 **(tool)** One declaration for each line.
- C-609 **(tool)** A `?:` only chooses a value and is never nested.
- C-610 **(tool)** Every `case` has braces with its `break` or `return` inside.
- C-611 **(tool)** No number without a name in a comparison or as the length of an array, except 0 and 1. In a formula a number that
  everybody knows may stand: `2 * radius`, `minutes / 60`. A test may compare with plain numbers.
- C-612 **(tool)** No `goto`.
- C-613 **(tool)** A pointer is compared with `NULL`, a number with a number. A `bool` stands alone: `if (found)`, not `if (found == true)`.
  `strcmp` returns 0 for equal texts: `if (strcmp(first, second) == 0)`.
- C-614 A cast is rare. It says what is wanted, `(double) total / count`, and never only quiets a warning.
- C-615 **(tool)** `if`, `else`, `for` and `while` always have braces, also for one line.

## 7. Loops

- C-701 **(tool)** The `for` declares its index: `for (int index = 0; index < count; ++index)`. An index and a count are `int`,
  so that -1 can say "none" and `CHECK_INT` can check them.
- C-702 **(tool)** No loop without a body.
- C-703 **(tool)** A loop that reads ends with the result of the reading function, never with `feof`.

## 8. Names and types

- C-801 **(tool)** Full words: `message`, `buffer`, `length`, `index`, never `msg`, `buf`, `len`, `idx`, `i` or `p`.
- C-802 **(tool)** Limits are `MAXIMUM_` and `MINIMUM_`, never `MAX` or `MIN`.
- C-803 **(tool)** No unit in a variable name, its comment says the unit. A time constant ends in `_MSEC`.
- C-804 **(tool)** A function that answers a question starts with `is` and returns `bool`: `isEmpty(list)`. No `has` and no `can`.
- C-805 **(tool)** A lookup is `getItemWithName(list, name)`, not `findItem` or `getItemByName`.
- C-806 **(tool)** No `unsigned`, `long` or `short` alone. Use `size_t` for sizes in bytes and `uint8_t` to `int64_t` where the size matters. Allowed
  are `unsigned char` for bytes, `unsigned int` for bits, `long long` for a result that is too large for an `int`, and `long` for the
  result of `ftell`. Yes or no is `bool`, `true` and `false`.
- C-807 **(tool)** Two values of one kind are `first` and `second`, `test` and `another`, not `valueA` and `valueB`.
- C-808 **(tool)** Structs, enums and files are `PascalCase`, functions and variables `camelCase`, constants `UPPER_SNAKE`.
- C-809 Arrays are plural, a number of things ends in `Count`.
- C-810 C has no namespaces, so a function of a header names its subject: `getWordCount`, not `getCount`.

## 9. Constants, errors and output

- C-901 **(tool)** A constant is a `#define` in the header, or at the top of the only file that uses it. A calculated or negative value has
  brackets: `#define BUFFER_SIZE (LINE_LENGTH + 2)`.
- C-902 **(tool)** No macro with parameters. Write a function. Only the test header has some, because they need `__FILE__` and `__LINE__`.
- C-903 There is one way to report a failure: the function returns `false`, `NULL` or a value of a status enum. The result itself comes back through
  the last parameter, a pointer.
- C-904 **(tool)** Only `main` ends the program, with `return 0;`, or with `return 1;` after an error. No `exit`, no `abort`, no `setjmp`.
- C-905 Output goes to `stdout`, errors go to `stderr`.
- C-906 **(tool)** Random numbers start from a fixed seed, so that every run is the same.
- C-907 **(tool)** No function that writes without knowing the size of its target: `gets`, `strcpy`, `strcat`, `sprintf`, and `%s`
  without a width in `scanf`. Use `fgets` and `snprintf`.
- C-908 **(tool)** The result of a function that reads is checked: `scanf`, `fgets`, `fread`. Texts become numbers with `strtoll` and
  `strtod`, not `atoi`.

## 10. Tests

- T-101 **(tool)** Tests use the small test header of the course, `examples/common/testing.h` with the guard `TESTING_H`. No project has a copy.
  No `assert`: a Release build leaves it out.
- T-102 **(tool)** Every file `test_Name.c` is a program with its own `main`.
- T-103 **(tool)** A test is a function `static void testName(void)`. Its comment is a sentence that says what must be true.
- T-104 **(tool)** `main` runs every test, also after one that failed, and ends with `return testResult();`.
- T-105 A test never waits and gives the same result in every run.
- T-106 Every change comes with a test that fails without it.

## 11. Commits

- G-101 One commit for one file, or for a header with its source. Every commit builds.
- G-102 The first line is `Name: What and why`, for example `WordList: Keep a copy of each word`. The name is the file without its ending.
