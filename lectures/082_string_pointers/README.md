# Walk a string with a pointer

A function counts the characters of a string with a pointer. Tests check it.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
cd build
ctest --output-on-failure
./test_Length
```

## Output

The tests end with this line:

```text
100% tests passed out of 1
```

The test program itself prints:

```text
checks: 3, failed: 0
```
