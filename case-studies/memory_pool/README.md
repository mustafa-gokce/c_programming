# Memory pool

A pool hands out memory blocks of one size. The free blocks form a list, so taking a
block and giving it back are one step each.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/pool
cd build
ctest --output-on-failure
```

## Output

```text
4 blocks for 8 bytes each
4 blocks for 24 bytes each
```

The tests end with this line:

```text
100% tests passed out of 1
```
