# Macro pitfalls

Two mistakes with macros, made on purpose: missing brackets, and an argument used twice.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

`gcc -std=c99 -E -P main.c` prints what the compiler sees, `main` stands at its end.

## Output

```text
33
9, calls = 2
```
