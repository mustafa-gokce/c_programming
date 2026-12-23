#include "testing.h"

#include "Answer.h"

/*
 * Both "yes" and "y" mean yes.
 */
static void testYes(void)
{
    CHECK_INT(isYes("yes"), true);
    CHECK_INT(isYes("y"), true);
}

/*
 * Another answer does not mean yes.
 */
static void testOtherAnswer(void)
{
    // check the start of "yes" and more than "yes" too
    CHECK_INT(isYes("no"), false);
    CHECK_INT(isYes(""), false);
    CHECK_INT(isYes("ye"), false);
    CHECK_INT(isYes("yesterday"), false);
}

int main(void)
{
    // run every test
    testYes();
    testOtherAnswer();

    // tell the result
    return testResult();
}
