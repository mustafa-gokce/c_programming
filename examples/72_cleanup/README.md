# Cleanup with goto

A function opens a file, asks for memory and reads the first line. Whatever fails, `goto` jumps to the one cleanup at its end.

Build and run, in this folder:

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type -fsanitize=address,undefined -fno-sanitize-recover=all main.c -o main
./main
./main missing.txt
```
