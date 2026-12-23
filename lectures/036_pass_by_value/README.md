# Pass by value

The function `swap` gets copies of two numbers. It swaps the copies, and the variables
of `main` stay.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

## Output

```text
main: 1 2
swap: 2 1
main: 1 2
```
