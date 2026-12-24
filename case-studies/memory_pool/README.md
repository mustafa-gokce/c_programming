# Memory pool

A pool hands out memory blocks of one size. The free blocks form a list, so taking a
block and giving it back are one step each.
`jobs.c` compares the time of the pool with the time of `malloc`, so it is built with
the optimizer.

## Build

```sh
cmake -S . -B build
cmake --build build
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

## Run

```sh
./build/pool
./build-release/pool_jobs
cd build
ctest --output-on-failure
```

## Output

```text
jobs 1 and 2
from first to second: 32 bytes
```

One run of `pool_jobs` as an example, your times are different:

```text
malloc: 0.658 s
pool:   0.488 s
same sums: yes
```

The tests end with this line:

```text
100% tests passed out of 1
```
