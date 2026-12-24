# Math functions

The program calculates with `sqrt`, `pow`, `floor`, `round` and `ceil`, and compares two
decimal numbers with `fabs` and a tolerance.

## Build

```sh
cmake -S . -B build
cmake --build build
```

With one command, the math library stands at the end:

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  main.c Measure.c -o main -lm
```

In PowerShell type the command on one line, without the `\`.

## Run

```sh
./build/main
cd build
ctest --output-on-failure
```

## Output

```text
diagonal: 4.472
floor: 4
round: 4
ceil: 5
price in 5 years: 92.74
sum: 0.30000000000000004
nearly the same
```

The tests end with this line:

```text
100% tests passed out of 1
```
