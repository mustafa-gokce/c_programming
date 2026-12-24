#include <stdint.h>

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

/*
 * A block that is given back two times is in the list only once.
 */
static void testGiveTwice(void)
{
    // pool must have memory
    struct Pool *pool = createPool(24, BLOCK_COUNT);
    if (pool == NULL) {
        CHECK_TRUE(pool != NULL);
        return;
    }

    // pool must have a free block
    void *block = takeBlock(pool);
    if (block == NULL) {
        CHECK_TRUE(block != NULL);
        freePool(pool);
        return;
    }

    // give it back two times, the second time is refused
    CHECK_INT(giveBlock(pool, block), GIVE_DONE);
    CHECK_INT(giveBlock(pool, block), GIVE_TWICE);

    // both blocks must be there
    void *blocks[BLOCK_COUNT] = {NULL};
    if (!takeTwo(pool, blocks)) {
        freePool(pool);
        return;
    }

    // the two must be different ones
    CHECK_TRUE(blocks[0] != blocks[1]);
    freePool(pool);
}

/*
 * An address that is not the start of a block of the pool is refused.
 */
static void testGiveForeign(void)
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

    // give back a variable with room for an address, and a byte inside a block
    unsigned char *first = blocks[0];
    int64_t number = 0;
    CHECK_INT(giveBlock(pool, &number), GIVE_FOREIGN);
    CHECK_INT(giveBlock(pool, first + 1), GIVE_FOREIGN);

    // give back the place behind the second block, where the blocks end
    unsigned char *second = blocks[1];
    unsigned char *end = second + (second - first);
    CHECK_INT(giveBlock(pool, end), GIVE_FOREIGN);
    freePool(pool);
}

int main(void)
{
    // run every test
    testTakeAndGive();
    testGiveTwice();
    testGiveForeign();

    // tell the result
    return testResult();
}
