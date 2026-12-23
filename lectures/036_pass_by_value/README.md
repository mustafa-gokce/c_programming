# Pass by value and swap

The function `swap` gets the addresses of two variables, so it can change them.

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
main: 2 1
```
