#include "testing.h"

#include "../include/Pool.h"

#define BLOCK_COUNT 2 // blocks of the pool in each test

/*
 * Take two blocks of a pool, and get whether both were there.
 */
static bool takeTwo(struct Pool *pool, void *blocks[])
{
    // iterate over blocks, the pool must have each one
    for (int index = 0; index < BLOCK_COUNT; ++index) {
        blocks[index] = takeBlock(pool);
        if (blocks[index] == NULL) {
            CHECK_TRUE(blocks[index] != NULL);
            return false;
        }
    }

    // both blocks are taken
    return true;
}

/*
 * A pool of two blocks gives two different ones, then none, then a returned one again.
 */
static void testTakeAndGive(void)
{
    // pool must have memory
    struct Pool *pool = createPool(24, BLOCK_COUNT);
    if (pool == NULL) {
        CHECK_TRUE(pool != NULL);
        return;
    }

    // both blocks must be there
    void *blocks[BLOCK_COUNT] = {NULL};
    if (!takeTwo(pool, blocks)) {
        freePool(pool);
        return;
    }

    // each block must have its own address, and there is no third one
    CHECK_TRUE(blocks[0] != blocks[1]);
    CHECK_TRUE(takeBlock(pool) == NULL);

    // give a block back, the next take gets it again
    giveBlock(pool, blocks[0]);
    CHECK_TRUE(takeBlock(pool) == blocks[0]);
    freePool(pool);
}

int main(void)
{
    // run every test
    testTakeAndGive();

    // tell the result
    return testResult();
}
