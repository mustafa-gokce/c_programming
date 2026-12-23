# Pointers

A pointer variable holds the address of another variable.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

## Output

One run as an example, the addresses are different on your computer:

```text
score  7
place  0x7ffe29f470ac
&score 0x7ffe29f470ac
```
