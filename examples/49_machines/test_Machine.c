#include "Machine.h"
#include "testing.h"

/*
 * Added hours change the machine of the caller.
 */
static void testAddHours(void)
{
    struct Machine press = {"press", 500, 480};
    addHours(&press, 8);
    CHECK_INT(488, press.timeSinceService);
}

/*
 * One hour before the interval, no service is due.
 */
static void testServiceNotDue(void)
{
    const struct Machine press = {"press", 500, 499};
    CHECK_INT(false, isServiceDue(&press));
}

/*
 * At the interval, the service is due.
 */
static void testServiceDue(void)
{
    const struct Machine press = {"press", 500, 500};
    CHECK_INT(true, isServiceDue(&press));
}

int main(void)
{
    // run the tests
    testAddHours();
    testServiceNotDue();
    testServiceDue();

    // the counts and the exit code
    return testResult();
}
