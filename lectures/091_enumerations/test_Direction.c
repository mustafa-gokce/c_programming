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

int main(void)
{
    // run every test
    testDirectionNames();

    // tell the result
    return testResult();
}
