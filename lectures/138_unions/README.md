# Unions

Both members of a `union` use the same memory, so the bytes of a number can be read.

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
size: 4
value: 11223344
bytes: 44 33 22 11
```
