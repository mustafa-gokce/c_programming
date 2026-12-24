# Pointer arithmetic

The program walks through an array with an index and with a pointer.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all main.c -o main
```

Windows GCC has no sanitizers: there, type it on one line without the two -f options.

## Run

```sh
./main
```

## Output

One run as an example, the addresses are different on your computer:

```text
index   250 0x7ffc048aaf60
index   120 0x7ffc048aaf64
index   399 0x7ffc048aaf68
index   80 0x7ffc048aaf6c
pointer 250 0x7ffc048aaf60
pointer 120 0x7ffc048aaf64
pointer 399 0x7ffc048aaf68
pointer 80 0x7ffc048aaf6c
prices[2]     399
*(prices + 2) 399
size in main     16
size in function 8
```
