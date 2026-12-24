#include "Direction.h"
#include "testing.h"

/*
 * The first direction has the name north.
 */
static void testFirstName(void)
{
    CHECK_TEXT("north", getDirectionName(DIRECTION_NORTH));
}

/*
 * The last direction has the name west.
 */
static void testLastName(void)
{
    CHECK_TEXT("west", getDirectionName(DIRECTION_WEST));
}

/*
 * A number that is no direction gives unknown.
 */
static void testInvalidNumber(void)
{
    CHECK_TEXT("unknown", getDirectionName(7));
}

/*
 * Each direction has its opposite on the other side.
 */
static void testOppositeDirection(void)
{
    CHECK_INT(DIRECTION_SOUTH, getOppositeDirection(DIRECTION_NORTH));
    CHECK_INT(DIRECTION_WEST, getOppositeDirection(DIRECTION_EAST));
    CHECK_INT(DIRECTION_NORTH, getOppositeDirection(DIRECTION_SOUTH));
    CHECK_INT(DIRECTION_EAST, getOppositeDirection(DIRECTION_WEST));
}

int main(void)
{
    // run the tests
    testFirstName();
    testLastName();
    testInvalidNumber();
    testOppositeDirection();

    // the counts and the exit code
    return testResult();
}
