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

int main(void)
{
    // run the tests
    testFirstName();
    testLastName();
    testInvalidNumber();

    // the counts and the exit code
    return testResult();
}
