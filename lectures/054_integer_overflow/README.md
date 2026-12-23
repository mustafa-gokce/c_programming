# Integer overflow

The sum of many prices can be too large for `int`, so it is calculated as `long long`.
With `int` the sanitizer would report undefined behaviour.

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

With `5000` typed:

```text
largest int: 2147483647
people: 5000
bus for each: 18
all trips: 2500000000
```
