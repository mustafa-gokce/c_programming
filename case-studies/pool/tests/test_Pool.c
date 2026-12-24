#include "../include/Pool.h"
#include "testing.h"

/*
 * A pool of two blocks gives two different ones, then none, then a returned one again.
 */
static void testTakeAndGive(void)
{
    struct Pool *pool = createPool(24, 2);
    if (pool == NULL) {
        CHECK_TRUE(pool != NULL);
        return;
    }

    // two blocks, each at its own address
    void *first = takeBlock(pool);
    void *second = takeBlock(pool);
    CHECK_TRUE(second != NULL);
    CHECK_TRUE(first != second);

    // no third one
    CHECK_TRUE(takeBlock(pool) == NULL);

    // a block that came back is used again
    giveBlock(pool, first);
    CHECK_TRUE(takeBlock(pool) == first);
    destroyPool(pool);
}

int main(void)
{
    testTakeAndGive();
    return testResult();
}
