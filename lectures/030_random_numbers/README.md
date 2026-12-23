# Random numbers

The program throws a die with `rand` and `srand` until a six comes.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra main.c -o main
```

## Run

```sh
./main
```

## Output

One run as an example, the seed is the time, so each run has other numbers:

```text
6 
throws: 1
```
