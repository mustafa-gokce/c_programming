# Size of types

`sizeof` tells how many bytes a `char`, an `int` and a `double` take.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra main.c -o main
```

## Run

```sh
./main
```

## Output

```text
size in bytes
char: 1
int: 4
double: 8
```
