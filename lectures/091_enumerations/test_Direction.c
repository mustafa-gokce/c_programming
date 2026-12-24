#include "testing.h"

#include "Direction.h"

/*
 * Every direction has its name, and a number that is no direction gives unknown.
 */
static void testDirectionNames(void)
{
    CHECK_TEXT(getDirectionName(DIRECTION_NORTH), "north");
    CHECK_TEXT(getDirectionName(DIRECTION_EAST), "east");
    CHECK_TEXT(getDirectionName(DIRECTION_SOUTH), "south");
    CHECK_TEXT(getDirectionName(DIRECTION_WEST), "west");
    CHECK_TEXT(getDirectionName(7), "unknown");
}

/*
 * Each direction has its opposite on the other side.
 * A number that is no direction has none.
 */
static void testOppositeDirection(void)
{
    CHECK_INT(getOppositeDirection(DIRECTION_NORTH), DIRECTION_SOUTH);
    CHECK_INT(getOppositeDirection(DIRECTION_EAST), DIRECTION_WEST);
    CHECK_INT(getOppositeDirection(DIRECTION_SOUTH), DIRECTION_NORTH);
    CHECK_INT(getOppositeDirection(DIRECTION_WEST), DIRECTION_EAST);
    CHECK_INT(getOppositeDirection(7), DIRECTION_COUNT);
}

int main(void)
{
    // run every test
    testDirectionNames();
    testOppositeDirection();

    // tell the result
    return testResult();
}
