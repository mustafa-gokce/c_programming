# Pointers

A pointer variable holds an address, and `*` reads and writes what stands there.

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
place  0x7ffe97d24908
&score 0x7ffe97d24908
&place 0x7ffe97d24910
*place 7
score  8
score  8
*place 5
```
