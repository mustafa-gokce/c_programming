# C style

How the C code of this course is written. It is plain C99. `python3 tools/check_style.py` checks the rules that are marked **(tool)**
and prints file, line and rule. It finds the usual mistakes, not every one, so the code is read too. Where only a part of a rule can be
checked, the rule says after **(read)** what a person looks for. `--fix` repairs the layout.
`python3 tools/run_cppcheck.py` looks for the mistakes that the compiler does not see.

A lecture sometimes has to show what a rule forbids. Then `style-exceptions.txt` names the file or folder, the rule and the reason. One line
there also frees a range of lectures that are older than a rule: `lectures/005-038/ C-611 names for numbers come in L046`. It can name several
rules: `C-401,C-603`.

## When a rule starts

The course teaches the rules one after the other, so the programs of the first sections do not follow all of them yet.

| From | Rules |
|---|---|
| section 1 | layout, names of files, `int main(void)`, `return 0;`, headers in sorted order |
| L008 | a start value for every variable, one declaration for each line |
| L015 | a name says the whole meaning, `looseEggCount` and not `left`; `const` for a value that stays, also for a whole array (L051); comments, also at the first of several blocks; before that a function has no blank line inside, so it needs none |
| L020 | checks come first and say what must be true, a value stands in one block with its check, `return 1;` after an error, an error is a sentence and goes to `stderr` |
| L021 | one requirement for each check; a `bool` has the name of an adjective or a participle |
| L025 | `++number` |
| L032 | at most 40 lines in a function, also in `main` |
| L033 | a value parameter is `const` in the definition |
| L034 | the result of a function in a last block of its own, also in a function of two statements |
| L037 | declare first, define after `main`, a block comment above the declaration |
| L039 | own headers and sources, `Minutes.h` and `Minutes.c`; the guard follows in L042 |
| L041 | `static` for functions of one file; in a source with a header they stand above the functions of the header, without a prototype |
| L043 | in the CMake file a header stands on the line of its source |
| L045 | a test ends with `return testResult();`, from L048 on with `testing.h`; the tested value is the first argument of a check |
| L046 | a `#define` for every number that needs a name, with a comment behind it; a calculation takes the names too; a sentence that two places print has a name |
| L048 | a program with functions that calculate has a test; `testing.h` is a group of its own among the includes |
| L055 | a test is a function `testName` with its sentence; an array goes to a function with its count |
| L056 | an array or a pointer that is only read points to `const`, and then the array of the caller is `const` too |
| L077 | a `bool` is checked with `CHECK_TRUE`; before that `CHECK_INT(isYes("no"), false)` |
| L080 | a value comes back through a pointer, the result says whether it worked; before that -1 says "none" |
| L087 | a block comment above every struct; a member that gets its value in the braces and never changes is `const` |
| L091 | a block comment above every enum and a comment behind each of its values; several results of a function are an enum, and the caller keeps them in this enum |
| L093 | a table for the whole program with `extern`; a `const` table outside the functions is `PascalCase` (`Rooms`, L094) |
| L101 | `sum += value` in the place of `sum = sum + value`, from L135 on also `\|=` and `&=` |
| L106 | the folders `include`, `src` and `tests` for case studies and programs of many files, `Settings.h` for what two files share, and the longer CMake file; the text adventure gets all of it in L117 |
| L107 | in a larger project a function in the CMake file adds each test, also the first one; L049 and L106 write the lines |
| L135 | flags are an enum: `0x01`, `0x02`, `0x04`, from L137 on `1 << 0`, `1 << 1`, `1 << 2` |
| L137 | `uint32_t` for bits and `int64_t` for large numbers |

The examples stand in the order of the lectures. An early example that a later lecture
opens again follows the rules of that lecture.

## 1. Layout

- C-101 **(tool)** A file is exactly what clang-format 18 makes of it with `.clang-format`: four spaces, 100 columns, one argument for each
  line when a call does not fit, `*` at the name (`const char *text`). The `{` of a function, a struct and a union has its own line,
  every other `{` stands at the end of its line.
- C-102 **(tool)** Lines end with LF, and the last line ends too.
- C-103 One blank line between two parts, never two.

## 2. Files

- C-201 **(tool)** Every project has its own folder with a `CMakeLists.txt`: `lectures/NNN_subject` or `case-studies/name`. NNN is the number of the
  lecture in which the folder begins, the subject has one to three words in lower case with `_` between them. In a small example all files lie
  in this one folder. A case study and `161_new_project` have the folders `include/`, `src/` and `tests/`, and only files with a `main` function lie
  beside them. A project uses no file of another project. The one folder for all of them is `lectures/048_common`, with the tools that the learners
  write.
- C-202 **(tool)** Every header that declares a function has a source with the same name: `WordList.h` and `WordList.c`.
- C-203 **(tool)** Headers and sources are named after their subject: `WordList.h`. The test of `WordList.c` is `test_WordList.c`.
  What two test files need stands in `test_Helpers.h` and `test_Helpers.c`. Other files with a `main` function are in lower case: `main.c`.
  The only endings are `.h` and `.c`.
- C-204 **(tool)** The include guard is `PROJECT_NAME_FILE_NAME_H`: `COUNTER_WORD_LIST_H` for `WordList.h` of the project `counter`. The name of the
  project stands in its `CMakeLists.txt`. No `#pragma once`.
- C-205 **(tool)** A source file starts with its own header and a blank line.
- C-206 **(tool)** Then come the standard library and the own headers, with a blank line between the two groups. Each group is sorted. A header
  of which the file uses nothing goes away. In a test
  `testing.h` is a group of its own between the two. `Line.h`, `Number.h` and `Words.h` stand with the own headers.
- C-207 **(tool)** Own headers are included with their relative path: `#include "WordList.h"` in a small example,
  `#include "../include/WordList.h"` with folders. A header of `lectures/048_common` is included with its name alone, because the build names
  this folder: `#include "testing.h"`.
- C-208 **(tool)** Write `#if defined(NAME)` and `#if !defined(NAME)`, not `#ifdef`. `#ifndef` is only for the guard. A switch for tests has
  the word TEST in its name: `#if !defined(LIST_TEST_REALLOC)`.
- C-209 **(tool)** No comment before the guard or the first include.
- C-210 **(tool)** Only headers of the C99 standard library are used. Code that is only for one system is in `src/posix/` or
  `src/windows/`. CMake chooses the file.
- C-211 **(tool)** A program writes `int main(int argc, char *argv[])`, or `int main(void)` when it takes no arguments.
- C-212 **(tool)** A program first declares its functions, each with a comment. Then comes `main`, then the other functions in the same
  order. `main` needs no declaration. In a test file the helpers and the tests
  stand above `main`, nothing stands below it.
- C-213 **(tool)** A source with a header has this order: includes, constants, enums and structs of this file, `static` helpers, then the
  functions of the header in the order of the header. A helper stands there with its comment and its body. It needs no prototype,
  only a table above it may ask for one.
- C-216 **(tool)** Every folder has a small `README.md`: what the program shows, then the parts `## Build`, `## Run` and `## Output` with commands
  that can be copied and with real output. It names every program of the folder, also one that is wrong on purpose, and the files that the program
  reads. A line has at most 90 characters. Code between ` stays on one line, and no line of a text starts with `+ ` or `- `: Markdown would
  begin a list there.

## 3. Declarations

- C-301 **(tool)** A header declares, the source defines. A header holds no function body, and no variable but the one of C-303.
  Only the test header does, because a test then needs one include and no second source (`style-exceptions.txt`).
- C-302 **(tool)** A function that only one file uses is `static`: every function that is not in the header, and every
  function of a program but `main`.
- C-303 **(tool)** A variable outside the functions is rare. It is `static`, or it is a table for the whole program: the header declares it
  with `extern`, its size and a block comment (`The rooms of the game, World.c defines them.`), and the source of this header defines it once:
  `extern const struct Room Rooms[ROOM_COUNT];`. A table that nobody changes is `const` in both places.
- C-304 **(tool)** A function without parameters has `(void)`. `()` would switch off the check of the arguments.
- C-305 **(tool)** A pointer itself is never `const`: `const char *text`, not `const char *const text`.
- C-306 **(tool)** A pointer or an array parameter through which nothing is written points to `const`: `const char *text`,
  `const int values[]`. When a table is `const`, the pointers in its structs point to `const` too:
  `const struct Room *exits[DIRECTION_COUNT];`.
- C-307 **(tool)** Numbers and enums are passed by value, a struct through a pointer; a small struct of two or three numbers may be a value
  (L149). A value parameter is `const` in the definition, unless the function changes it; the declaration has no `const`:
  `int getMinutes(int hour);`.
- C-308 An array goes to a function together with its length: `int getSum(const int values[], int count)`. From the pointers on (L081) a text is
  `const char *text`.
- C-309 **(tool)** Every function but `main` has a block comment above its first declaration.
- C-310 **(tool)** Every parameter has a name, in the declaration too, and also in a pointer to a function: `bool (*rule)(int value)`.
  Wrong: `int getLevel(const struct Tank *);`
- C-311 **(tool)** A header does not change with a build option. The source decides with `#if defined(NAME)`.
- C-312 **(tool)** `//` lines stand in a header only above a forward declaration and say for what it is: `// only Pool.c knows the members`.
  A group of macros or a table has a block comment. Wrong: `// setters of the tank`

## 4. Structs, enums and memory

- C-401 **(tool)** Write `struct WordList` and `enum ColorType` everywhere. `typedef` is only for the type of a library that asks for it.
- C-402 **(tool)** Every member of a struct or union has a short comment at the end of its line.
- C-403 **(tool)** The name of an enum ends in `Type`. Its values start with the rest of the name, and the first one is 0. It is
  `COLOR_UNKNOWN` when a value can be missing. Results of a function start with the good one, `WALK_DONE`.
- C-404 **(tool)** The result of `malloc`, `calloc`, `realloc` and `fopen` is kept in a variable and compared with `NULL` at once.
- C-405 **(tool)** New memory needs no cast, and its size comes from the variable: `malloc(count * sizeof(*numbers))`.
- C-406 **(tool)** The result of `realloc` goes into a new variable. The old memory is still there when `realloc` fails.
- C-407 **(tool)** The comment of a function that returns a pointer without `const` says to whom the memory belongs: `The caller frees it.`
- C-408 **(tool)** A header whose `createName` returns a pointer has `freeName` too: `createPool` and `freePool`, never `destroyPool`.
- C-409 All memory is freed once and every file is closed, also when a function leaves early. A pointer that is used again after `free` gets
  `NULL` first. The tests run with the address sanitizer, which finds what they forgot to free.
- C-410 **(tool)** Every struct, union and enum has a block comment above it that says what it is: `One loan of the list.`
- C-411 **(tool)** Every value of an enum has its number, a comma, also behind the last one, and a short comment:
  `GIVE_TWICE = 2, // it is free already`. What a program stores, sends or converts always has numbers, because a new value in the middle would
  change old files. Two enums need none: one that counts the lines of a table (`DIRECTION_NORTH = 0` first, `DIRECTION_COUNT` last; L091 shows how
  the names count up), and one that never leaves the program. Only that one may be called after its thing: `enum MenuScreen`.
- C-412 **(tool)** Flags are an enum of their own, `enum FlagType` or `enum ItemFlagType`, with one bit for each value and without `NONE` and
  `UNKNOWN`: `ITEM_FLAG_KEY = 0x01,`. A sum of flags is a `#define`, a set of flags is an `unsigned int`, from L137 on a `uint32_t`. Wrong:
  `#define FLAG_BOLD 0x01` and below it `#define FLAG_ITALIC 0x02`
- C-413 **(tool)** The converters of an enum stand directly below it, first to the text, then from the text. `fromColorType` is a `switch`,
  `toColorType` a chain of `if` that ends with `return COLOR_UNKNOWN;`. Their comments are `Color type to string.` and `String to color type.`, and
  the parameter has the name of the type: `const char *fromColorType(enum ColorType colorType);`. One direction alone may be called `getColorName`.
- C-414 **(tool)** The value of an enum is kept in a variable of this enum: `const enum LineType result = readLine(line, LINE_SIZE, file);`. Only the
  index of a table is an `int`. Wrong: `const int result = readLine(line, LINE_SIZE, file);`

```c
// new memory must be there, else the list keeps the old one
int *numbers = realloc(list->numbers, capacity * sizeof(*numbers));
if (numbers == NULL) {
    return false;
}
```

## 5. Comments

- C-501 **(tool)** A block comment has `/*` and `*/` on their own lines and one complete sentence on each line between them, with a capital letter
  or a digit at its start and a full stop at its end. The stars stand below each other.
- C-502 **(tool)** A `//` comment has one line. It is short, starts in lower case, has no full stop and is no question.
- C-503 **(tool)** A `//` comment stands at the start of a block or after a blank line, directly above the code it describes.
  A block comment above a group of `#define` lines has a blank line above it.
- C-504 **(tool)** No `TODO` and no `FIXME`.
- C-505 **(tool)** Warnings of tools are repaired in the code, not switched off. A single `// NOLINT` is allowed.
- C-506 **(tool)** Every block of a function starts with a comment that says what the block does. A block is what stands after a
  blank line, and the lines at the start are the first block; the body of a loop or of a branch with several blocks
  has a comment at its first one too. Closing a file and showing a result are two blocks.
  A function that only gives a member says what it gives: `// expose the level`. Another function of a single block may stand without a comment, and the
  converter of an enum, `fromColorType` and `toColorType`, has none.
- C-507 **(tool)** The comment of a function starts with a verb: `Get ...`, `Set ...`, `Add ...`, `Print ...`. The one of a question starts with
  `Check`: `Check whether the answer means yes.` Only a converter (C-413) and a test (T-103) have their own form. **(read)** the other verbs
- C-508 `// NOTE: ` marks a real trap. It is rare.
- C-510 **(tool)** The result of a function stands in a last block of its own: a blank line, a comment, the `return`. Only a body that is nothing but
  the `return` needs none, and a label may stand above it. `return 0;` at the end of `main` is no result.
  Wrong: `tank->level += litres;` and `return true;` in one block
- C-511 **(tool)** Behind the code stand comments only for members, constants, values of an enum and rows of a table, never behind a statement.
- C-512 **(tool)** The comment of an `if` stands above it. A branch with a comment of its own starts on a new line below this comment.
- C-513 **(tool)** The words are always the same. A check says what must be true, `// day must be a number`, or shortly what is looked at,
  `// check the name`, never `check if`. A step is an order: `// create the list`, `// iterate over loans`,
  `// expose the sum`, `// notify the user`, `// warn the user`, `// do not proceed further`. **(read)** no comment says the wrong case, and none is
  only a label. The same thing is said with the same words in every file: what a function returns is its result, not its answer, and nothing is
  numbered. A failure is `The result is false when the file cannot be opened.`, a typed word `// check the word back`, and what goes to the caller
  through the last parameter `// hand the sum back`. Wrong: `// too long: ask again`, `// the names of the weekdays` above the line that prints
  them, `// one packet` and `// empty, too long, no such day` above the checks of a test, `// first: file must open`, `The answer says whether it
  worked.`, `Return false when it cannot be opened.`, `An empty list gives -1.`
- C-514 **(tool)** A comment is no code that was switched off. **(read)** It speaks of the program, never of its history: no `now`, `no longer` or `new`
  about the code. Wrong: `// the list is now sorted, before it was not`
- C-515 `python3 tools/run_cppcheck.py` prints nothing. The code is changed first; what a lecture shows on purpose stands with its reason in
  `tools/cppcheck-list.txt`.

## 6. Function bodies

- C-601 **(tool)** A decimal number has no `U` at the end, only a number that is shifted has one: `1U << position`. The hex number of a
  check sum may have it: `0x1021U`. A `float` has an `F`: `4.5F`. Hex digits are upper case: `0xFF`.
- C-602 **(tool)** `(void) name;` is only for a parameter that is not needed, never for the result of a function.
- C-603 **(tool)** Write `++index`, not `index++`, not `index += 1` and not `index = index + 1`.
- C-604 **(tool)** Every variable gets its first value where it is declared: `struct WordList wordList = {0};`.
- C-605 **(tool)** The length of an array is a constant, never a variable. No `alloca`.
- C-606 **(tool)** Checks come first and leave the function early. There is no `else` after them. Each check has one requirement, a range is one:
  `number < 1 || number > DAY_COUNT`. Two values with `||` are two checks. Wrong: `if (count != 2 || !readNumber(words[1], &number)) {`.
  The work stands below the check, behind a blank line, never inside of it, and no `else` only leaves. A check that reports an error leaves when
  work follows: in a loop with `continue` or `break`. Wrong: `if (block != NULL) {`, the whole work, `}`,
  `return block;`
- C-607 **(tool)** Every local value that does not change is `const`: a number, an array and a struct, in a test too. A `static` variable
  outside the functions follows this rule as well, and so does a member that gets its value in the braces and never changes:
  `const int capacity; // capacity in litres`. A pointer itself is never `const` (C-305). The check asks GCC: it puts `const` in
  front of each value, and where no error and no warning comes, the word was missing. GCC does not see that `qsort` or a swap writes over a
  whole struct; `style-exceptions.txt` names these places.
- C-608 **(tool)** One declaration for each line.
- C-609 **(tool)** A `?:` only chooses a value. It is never nested, never an action, and never a minimum or maximum made by hand: that is a small
  function. Wrong: `open ? closeTank(tank) : openTank(tank);`, `level < 0 ? 0 : level`
- C-610 **(tool)** Every `case` has braces with its `break` or `return` inside. The `UNKNOWN` case stands on `default: {` at the end. A `switch`
  over an enum without `UNKNOWN` has one `case` for each value and no `default`, so that the compiler names a forgotten one (L092).
- C-611 **(tool)** No number without a name in a comparison, a calculation, a `return`, behind `case` or as the length of an array. Free are 0 and
  1, and in a calculation 2 as a half or a pair (`2 * radius`) and 8, the bits of a byte. The positions of a line or a format stand under a comment
  that names them. A number as an argument is right when the function says what it means: `getMinutes(9, 30)`. The data between braces and the
  numbers of a test need no name. Wrong: `24 * 60`, `return 85;`
- C-612 **(tool)** No `goto` and no `do`.
- C-613 **(tool)** A pointer is compared with `NULL`, a number with a number. A `bool` stands alone: `if (found)`, not `if (found == true)`.
  `strcmp` returns 0 for equal texts: `if (strcmp(first, second) == 0)`. The other functions of the library that give an `int` are compared too, and
  so are members and bits: `ferror(file) != 0`, `list->count == 0`, `(style & FLAG_BOLD) != 0`.
- C-614 A cast is rare. It says what is wanted, `(double) total / count`, and never only quiets a warning.
- C-615 **(tool)** `if`, `else`, `for` and `while` always have braces, also for one line.
- C-616 **(tool)** A value and its check are one block. The comment stands above the value and the `if` directly below it:
  `// room must have this exit`, `const struct Room *next = game->place->exits[way];`, `if (next == NULL) {`. A variable that the check fills stands
  there too: `int height = 0;`, the question, `if (scanf("%d", &height) != 1) {`. When the file or the memory is not needed any more,
  `fclose(file);` stands between the two. Wrong: value, blank line, comment, check
- C-617 **(tool)** A function has at most 40 lines between its braces. `main` is short: it reads the arguments, calls functions and returns 0 or 1.
  What a test could ask stands in a function. A function, a constant or a parameter that nobody uses goes away.
- C-618 **(tool)** A value that is added goes into its sum with `+=`: `sum += distance;`. The same holds for `-=` and for bits: `style |= FLAG_BOLD;`,
  `style &= ~FLAG_BOLD;`. Wrong: `sum = sum + distance;`

## 7. Loops

- C-701 **(tool)** The `for` declares its index: `for (int index = 0; index < count; ++index)`. An index and a count are `int`,
  so that -1 can say "none" and `CHECK_INT` can check them.
- C-702 **(tool)** No loop without a body.
- C-703 **(tool)** A loop that reads ends with the result of the reading function, never with `feof`.

## 8. Names and types

- C-801 **(tool)** Full words: `message`, `buffer`, `length`, `index`, `result`, never `msg`, `buf`, `len`, `idx`, `ret`, `res`, `it`, `i` or `p`.
  A helper for a width names the type: `readUint16`, `storeUint32`, never `getU16` or `rd32`.
- C-802 **(tool)** Limits are `MAXIMUM_LEVEL` and `minimumLevel`, never `MAX` or `MIN`, also not at the end: `LEVEL_MAX`. `INT_MAX` and its family
  are names of the library.
- C-803 **(tool)** No unit in a variable name, its comment says the unit. A time constant ends in `_PERIOD_MSEC`, `_TIMEOUT_MSEC` or `_DELAY_MSEC`:
  `RETRY_PERIOD_MSEC`. Wrong: `RETRY_MS`, `RETRY_TIME`
- C-804 **(tool)** A function that answers a question starts with `is` and returns `bool`: `isEmpty(list)`. No `has` and no `can`. A `bool`
  variable, parameter or member is an adjective or a participle: `tall`, `written`, `done`, not `isTall`, `hasKey` or `mayRide`.
- C-805 **(tool)** A lookup is `getItemWithName(list, name)`, not `findItem` or `getItemByName`.
- C-806 **(tool)** No `unsigned`, `long` or `short` alone. Use `size_t` for sizes in bytes and `uint8_t` to `int64_t` where the size matters.
  Allowed are `unsigned char` for the bytes of any object, `long long` for `strtoll` and in a union of the largest types, and `long` for the result
  of `ftell`. Until L137 `unsigned int` holds bits and `long long` a result that is too large for an `int`, then `uint32_t` and `int64_t` do. Yes or
  no is `bool`, `true` and `false`.
- C-807 **(tool)** Two values of one kind are `first` and `second`, `test` and `another`, not `valueA` and `valueB`, not `value1` and `value2`.
- C-808 **(tool)** Structs, enums and files are `PascalCase`, functions and variables `camelCase`, constants `UPPER_SNAKE`. A `const` table or text
  outside the functions is `PascalCase`: `Rooms`, `Commands`. Inside a function it is `camelCase` like every other value.
- C-809 **(tool)** Arrays are plural, a number of things ends in `Count`: `matchCount`, not `matches` or `numberOfMatches`, and `eggCount`, not
  `eggs`. Only a measure has a plural name: `minutes`, `cents`. **(read)** One number has
  no plural name: the result of `strcmp` for two names is `order`, not `names`.
- C-810 C has no namespaces, so a function of a header names its subject: `getWordCount`, not `getCount`.

## 9. Constants, errors and output

- C-901 **(tool)** A constant is a `#define` in the header, or at the top of the only file that uses it. A calculated or negative value has
  brackets: `#define BUFFER_SIZE (LINE_LENGTH + 2)`. What follows from another constant is calculated from it:
  `#define WEEK_LENGTH (7 * DAY_LENGTH) // hours`. A test calculates how many lines its table has: `sizeof(texts) / sizeof(texts[0])`.
  **(read)** no value hides that it follows from another one. Wrong: `#define WEEK_LENGTH 168`.
  The width in a format cannot take a name, so a note says from where it comes:
  `// NOTE: %23[^;] reads at most TEXT_SIZE - 1 characters, change both together`. The block comment of the constant names the file with the format.
- C-902 **(tool)** No macro with parameters. Write a function. Only the test header has some, because they need `__FILE__` and `__LINE__`.
- C-903 **(tool)** There is one way to report a failure: the function returns `false`, `NULL` or a value of a status enum. The result itself comes
  back through the last parameter, a pointer. From L091 on several results are an enum, never a list of `#define`, and one result never means two
  things: `enum LoadType loadText(struct LoanList *list, const char *path, int *wrongLine);`. What a function makes or reads is a result too:
  `bool makeLoan(const char *name, const char *thing, int day, struct Loan *loan);`. An object that the function changes stands first,
  `addLoan(list, loan)`, and so does an array that it fills, with its size behind it, as in `snprintf` and `fgets`:
  `getLabel(label, size, name, number)`, `readLine(line, size, file)`.
- C-904 **(tool)** Only `main` ends the program, with `return 0;`, or with `return 1;` after an error. No `exit`, no `abort`, no `setjmp`.
- C-905 **(tool)** Output goes to `stdout`, errors go to `stderr`. A program talks to its user in one place: only `main.c`, or the one source that
  is its terminal, writes there, and `testing.h` in a test. Every other source gives its result back.
  In the loan list `Command.c` is this place besides `main.c` (`style-exceptions.txt`).
- C-906 **(tool)** Random numbers start from a fixed seed, so that every run is the same.
- C-907 **(tool)** No function that writes without knowing the size of its target: `gets`, `strcpy`, `strcat`, `sprintf`, and `%s`
  without a width in `scanf`. Use `fgets` and `snprintf`.
- C-908 **(tool)** The result of a function that reads is checked: `scanf`, `fgets`, `fread`. Texts become numbers with `strtoll` and
  `strtod`, not `atoi`.
- C-909 **(tool)** Every constant and every variable outside the functions has its comment behind it, with the unit:
  `#define LINE_SIZE 64 // room for 63 characters and '\0'`. The size of a text always says it like this, more words may follow. When Enter
  comes into the array too, it says `room for 62 characters, Enter and '\0'`. Wrong: `#define LINE_SIZE 64 // room for one line`.
  A table of several lines may have its comment above.
- C-910 **(tool)** A program with folders has `include/Settings.h` for what somebody may tune and for what two of its files share. Each group stands
  under a block comment that says what it is: `The input of the user.` What only one source needs because of its method stays at the top of this
  source, and two programs of one folder may have the same constant. A struct or an enum that two of them need stands once, in a header.
  Wrong: `#define LINE_SIZE 64` in `main.c` and in `Store.c`, `struct Job` in `main.c` and in `jobs.c`
- C-911 **(tool)** A sentence for the user stands once in a file. What is printed at two places has a name that ends in `_MESSAGE`:
  `#define READ_MESSAGE "Cannot read %s.\n" // answer when the file cannot be read`, `fprintf(stderr, READ_MESSAGE, path);`
- C-912 **(tool)** An error is a sentence with a capital letter and a full stop, also in a source that is the terminal of its program and behind
  a value: `Not a card: %s.` Only the usage has none: `Usage: %s FILE`.
  It is the same one for the same reason: `Not enough memory.`, `That is not a number.` **(read)** A program
  that ends with 1 has said why. Wrong: `the day is not a number`, `Cannot read the file.` and in the same source `Cannot read this file.`

## 10. Tests

- T-101 **(tool)** Tests use the small test header of the course, `lectures/048_common/testing.h` with the guard `TESTING_H`. No project has a copy.
  The tested value stands first: `CHECK_INT(getSum(values, 3), 23)`. No `assert`: a Release build leaves it out.
- T-102 **(tool)** Every file `test_Name.c` is a program with its own `main`.
- T-103 **(tool)** A test is a function `static void testName(void)`. **(read)** Its comment is a sentence that says what must be true.
  Wrong: `The borders of a list that has grown.`
- T-104 **(tool)** `main` runs every test, also after one that failed, and ends with `return testResult();`. Its two comments are always
  `// run every test` and `// tell the result`.
- T-105 **(tool)** A test never waits. **(read)** It gives the same result in every run.
- T-106 **(tool)** No check is always true. Wrong: `CHECK_TRUE(true);`. **(read)** Every change comes with a test that fails without it.
- T-107 Many inputs stand in a table, and one loop walks through it. From the structs on (L087) a line of the table is a `const struct`:
  `{ROOM_BEACH, false, "north", "You are in the hall."}`. Wrong: ten copies of one test
- T-108 A converter is tested for every value of its enum and for one that it does not know.
- T-109 **(tool)** From L048 on a program whose header has a function with a result has a test.
- T-110 **(tool)** What a function may refuse to give, such as new memory or a block of a pool, is checked before the test uses it: `if (copy == NULL) {`,
  `CHECK_TRUE(copy != NULL);`, `return;`.
- T-111 **(tool)** Yes or no is checked with `CHECK_TRUE`: `CHECK_TRUE(isEmpty(list));`, `CHECK_TRUE(!written);`, and two of them with
  `CHECK_TRUE(loaded.open == saved.open);`. Wrong: `CHECK_INT(isEmpty(list), true);`

## 11. Commits

- G-101 One commit for one file, or for a header with its source. Every commit builds.
- G-102 The first line is `Name: What it does`, an order with at most 72 characters, for example `WordList: Keep a copy of each word`. The name is
  the file without its ending.
