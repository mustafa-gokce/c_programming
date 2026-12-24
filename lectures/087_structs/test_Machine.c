#include "testing.h"

#include "Machine.h"

/*
 * Added hours change the machine of the caller.
 */
static void testAddHours(void)
{
    struct Machine press = {"press", 500, 480};
    addHours(&press, 8);
    CHECK_INT(press.timeSinceService, 488);
}

/*
 * One hour before the interval, no service is due.
 */
static void testServiceNotDue(void)
{
    const struct Machine press = {"press", 500, 499};
    CHECK_TRUE(!isServiceDue(&press));
}

/*
 * At the interval, the service is due.
 */
static void testServiceDue(void)
{
    const struct Machine press = {"press", 500, 500};
    CHECK_TRUE(isServiceDue(&press));
}

int main(void)
{
    // run every test
    testAddHours();
    testServiceNotDue();
    testServiceDue();

    // tell the result
    return testResult();
}
