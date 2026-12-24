#include <stdio.h>

#include "include/Pool.h"

#define BLOCK_COUNT 4 // blocks in the pool
#define POOL_COUNT 2  // pools, one after the other

int main(void)
{
    // choose a size for small things and one for larger things
    const size_t sizes[POOL_COUNT] = {8, 24};

    // create the pools, each one is freed before the next one
    for (int index = 0; index < POOL_COUNT; ++index) {
        // pool must have memory
        struct Pool *pool = createPool(sizes[index], BLOCK_COUNT);
        if (pool == NULL) {
            fprintf(stderr, "Not enough memory.\n");
            return 1;
        }

        // show the size that was asked for, and free the pool
        printf("%d blocks for %zu bytes each\n", BLOCK_COUNT, sizes[index]);
        freePool(pool);
    }
    return 0;
}
