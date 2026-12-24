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
jobs 1 and 2
from first to second: 32 bytes
```

The tests end with this line:

```text
100% tests passed out of 1
```
