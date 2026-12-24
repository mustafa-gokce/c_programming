# Read-only strings

An array holds its own copy of a string.
`const char *` points to a string literal that must not change.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

## Output

```text
array   tsv
pointer csv
```
