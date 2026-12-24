# Generic pointers

With `void *` one function swaps two variables of any type. Tests check it.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
cd build
ctest --output-on-failure
./test_Exchange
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
