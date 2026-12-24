# Pointers to functions

A function counts the values for which a rule is true. The rule is passed as a pointer.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
cd build
ctest --output-on-failure
./test_Rules
```

## Output

The tests end with this line:

```text
100% tests passed out of 1
```

The test program itself prints:

```text
checks: 4, failed: 0
```
