# Addresses

The operator `&` gives the address of a variable and of each element of an array.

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
shipping  0x7fff1e4a7a08
prices[0] 0x7fff1e4a7a10
prices[1] 0x7fff1e4a7a14
prices[2] 0x7fff1e4a7a18
prices[3] 0x7fff1e4a7a1c
```
