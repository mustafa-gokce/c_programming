# Header and source files

The program works out the minutes between two times of a day.
The functions stand in `Minutes.c`, their declarations in `Minutes.h`.
`Day.h` has the length of a day, and `test_Minutes.c` checks the functions.

## Build

```sh
cmake -S . -B build
cmake --build build
gcc -std=c99 -pedantic-errors -Wall -Wextra -Werror=return-type test_Minutes.c Minutes.c -o test_Minutes
```

## Run

```sh
./build/main
./test_Minutes
```

## Output

```text
90 minutes
1 h 30 min
810 minutes left
25:00 gives -1
```

The test prints:

```text
checks: 4, failed: 0
```
