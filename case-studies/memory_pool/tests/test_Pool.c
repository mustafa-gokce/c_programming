#include "testing.h"

#include "../include/Pool.h"

/*
 * A size becomes the next multiple of a block, and a multiple stays as it is.
 */
static void testRoundUp(void)
{
    // round up to one block, then the sizes around it
    const size_t block = roundUp(1);
    CHECK_TRUE(roundUp(block - 1) == block);
    CHECK_TRUE(roundUp(block) == block);
    CHECK_TRUE(roundUp(block + 1) == 2 * block);
}

int main(void)
{
    // run every test
    testRoundUp();

    // tell the result
    return testResult();
}
