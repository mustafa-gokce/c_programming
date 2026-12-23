#include "Answer.h"
#include "testing.h"

/*
 * Both "yes" and "y" mean yes.
 */
static void testYes(void)
{
    CHECK_INT(true, isYes("yes"));
    CHECK_INT(true, isYes("y"));
}

/*
 * Another answer does not mean yes.
 */
static void testOtherAnswer(void)
{
    // also not the start of "yes", or more than "yes"
    CHECK_INT(false, isYes("no"));
    CHECK_INT(false, isYes(""));
    CHECK_INT(false, isYes("ye"));
    CHECK_INT(false, isYes("yesterday"));
}

int main(void)
{
    // run the tests
    testYes();
    testOtherAnswer();

    // the counts and the exit code
    return testResult();
}
