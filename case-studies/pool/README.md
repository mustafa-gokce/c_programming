# Memory pool

A pool hands out memory blocks of one size. The free blocks form a list, so taking a block and giving it back are one step each.

Build and run it in this folder:

1. `cmake -S . -B build`
2. `cmake --build build`
3. `./build/pool`
4. `cd build`
5. `ctest --output-on-failure`

`jobs.c` compares the time of the pool with the time of `malloc`. Build it with the optimizer and run it a few times:

1. `gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type -O2 jobs.c src/Pool.c -o jobs`
2. `./jobs`
