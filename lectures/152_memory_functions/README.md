# Memory functions

The program keeps the five newest temperatures: `memcpy` copies the array, `memmove` moves
its elements, and `memset` sets them to 0.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/main
cd build
ctest --output-on-failure
```

## Output

```text
saved: 20 22 19 18 21
now: 23 20 22 19 18
cleared: 0 0 0 0 0
```

The tests end with this line:

```text
100% tests passed out of 1
```
