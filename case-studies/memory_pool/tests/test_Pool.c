#include "testing.h"

#include "../include/Pool.h"

/*
 * A pool of two blocks can be created and freed.
 */
static void testCreate(void)
{
    // pool must have memory
    struct Pool *pool = createPool(24, 2);
    CHECK_TRUE(pool != NULL);

    // free all of it with one call
    if (pool != NULL) {
        freePool(pool);
    }
}

int main(void)
{
    // run every test
    testCreate();

    // tell the result
    return testResult();
}
