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

/*
 * A block that is given back two times is in the list only once.
 */
static void testGiveTwice(void)
{
    struct Pool *pool = createPool(24, 2);
    if (pool == NULL) {
        CHECK_TRUE(pool != NULL);
        return;
    }

    // the second time is refused
    void *block = takeBlock(pool);
    CHECK_INT(GIVE_DONE, giveBlock(pool, block));
    CHECK_INT(GIVE_TWICE, giveBlock(pool, block));

    // so two takes give two different blocks
    void *first = takeBlock(pool);
    void *second = takeBlock(pool);
    CHECK_TRUE(first != second);
    destroyPool(pool);
}

/*
 * An address that is not the start of a block of the pool is refused.
 */
static void testGiveForeign(void)
{
    struct Pool *pool = createPool(24, 2);
    if (pool == NULL) {
        CHECK_TRUE(pool != NULL);
        return;
    }
    unsigned char *first = takeBlock(pool);
    unsigned char *second = takeBlock(pool);

    // a variable, and a byte inside a block
    long long number = 0;
    CHECK_INT(GIVE_FOREIGN, giveBlock(pool, &number));
    CHECK_INT(GIVE_FOREIGN, giveBlock(pool, first + 1));

    // one block behind the second one, where the blocks end
    unsigned char *end = second + (second - first);
    CHECK_INT(GIVE_FOREIGN, giveBlock(pool, end));
    destroyPool(pool);
}

int main(void)
{
    testTakeAndGive();
    testGiveTwice();
    testGiveForeign();
    return testResult();
}
