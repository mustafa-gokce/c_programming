# Array of strings

A function finds the number of a weekday in an array of names. Tests check it.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
cd build
ctest --output-on-failure
./test_Weekday
```

## Output

The tests end with this line:

```text
100% tests passed out of 1
```

The test program itself prints:

```text
checks: 8, failed: 0
```
