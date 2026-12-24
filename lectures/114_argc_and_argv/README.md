# Command-line arguments

The program gets a file name in `argv` and prints the file with line numbers.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o show
```

## Run

```sh
./show main.c
```

## Output

The first lines of the output:

```text
  1 #include <stdbool.h>
  2 #include <stdio.h>
  3 
  4 #define ARGUMENT_COUNT 2 // the program's name and one file
  5 
```
