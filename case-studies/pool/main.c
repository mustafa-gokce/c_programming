#include <stdio.h>

#include "include/Pool.h"

#define BLOCK_COUNT 4
#define POOL_COUNT 2

int main(void)
{
    // one pool for small things and one for larger things
    const size_t sizes[POOL_COUNT] = {8, 24};

    // each pool is destroyed before the next one is created
    for (int index = 0; index < POOL_COUNT; ++index) {
        struct Pool *pool = createPool(sizes[index], BLOCK_COUNT);
        if (pool == NULL) {
            fprintf(stderr, "no memory for the pool\n");
            return 1;
        }
        printf("%d blocks for %zu bytes each\n", BLOCK_COUNT, sizes[index]);
        destroyPool(pool);
    }
    return 0;
}
