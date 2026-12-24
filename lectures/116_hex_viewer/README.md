# Hex viewer

The program prints the bytes of a file in hex and as characters.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all main.c -o hexview
```

Windows GCC has no sanitizers: there, type it on one line without the two -f options.

## Run

```sh
./hexview main.c
```

The program of `115_binary_files` writes a file of bytes, `number.bin`. Try that one
too.

## Output

The first lines of the output:

```text
23 69 6e 63 6c 75 64 65  #include
20 3c 73 74 64 69 6f 2e   <stdio.
68 3e 0a 0a 23 64 65 66  h>..#def
69 6e 65 20 41 52 47 55  ine ARGU
4d 45 4e 54 5f 43 4f 55  MENT_COU
```
