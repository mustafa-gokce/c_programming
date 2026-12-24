# Cleanup with goto

A function prints the first line of a file. Whatever fails, `goto` leads to one cleanup.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all main.c -o main
```

Windows GCC has no sanitizers: there, type it on one line without the two -f options.

## Run

```sh
./main
./main missing.txt
```

## Output

The first line of `main.c`:

```text
#include <stdbool.h>
```

`./main missing.txt` prints an error:

```text
Cannot read missing.txt.
```
