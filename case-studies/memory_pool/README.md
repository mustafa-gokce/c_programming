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
```

## Output

```text
first is block 0
second is block 1
third is block 0
a job has 16 bytes
a block has 24 bytes
```
