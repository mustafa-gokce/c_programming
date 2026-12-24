# malloc and free

The program asks how many votes there are and gets memory for them on the heap.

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

With three votes typed, the address is different on your computer:

```text
How many votes? 3
Vote 1: 4
Vote 2: 5
Vote 3: 3
average: 4.0
votes at 0x602000000010
```
