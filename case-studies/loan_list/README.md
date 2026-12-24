# Loan list

A program that keeps a list of borrowed things: who has what, and since which day.
Only tests use its parts so far, the program comes in lecture 110.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
cd build
ctest --output-on-failure
```

## Output

The tests end with this line:

```text
100% tests passed out of 3
```
