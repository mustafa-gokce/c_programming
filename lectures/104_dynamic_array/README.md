# Dynamic array

A list grows with `realloc` when it is full. Tests check it.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all \
  -I../048_common test_List.c List.c -o test_List
```

Windows GCC has no sanitizers: there, type it on one line without the two -f options.

## Run

```sh
./test_List
```

## Output

```text
checks: 16, failed: 0
```
