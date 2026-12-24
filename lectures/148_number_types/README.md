# Number types

The program prints the size and the largest value of `short`, `int`, `unsigned int` and
`long`, calculates below 0 with and without a sign, and keeps one price as `float` and as
`double`.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

## Output

```text
short: 2 bytes, up to 32767
int: 4 bytes, up to 2147483647
unsigned int: 4 bytes, up to 4294967295
long: 8 bytes, up to 9223372036854775807
unsigned: 4294967246 GB free
int: -50 GB free
The disk is in use.
float: 4 bytes, 1234567.88
double: 8 bytes, 1234567.89
```

On Windows, `long` has 4 bytes and goes up to 2147483647.
