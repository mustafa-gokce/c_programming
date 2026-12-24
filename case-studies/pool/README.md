# Memory pool

A pool hands out memory blocks of one size. The free blocks form a list, so taking a block and giving it back are one step each.

Build and run it in this folder:

1. `cmake -S . -B build`
2. `cmake --build build`
3. `./build/pool`
4. `cd build`
5. `ctest --output-on-failure`
