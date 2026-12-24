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

/*
 * Only the machines at their interval are counted.
 */
static void testCountServiceDue(void)
{
    const struct Machine machines[] = {{"drill", 200, 40}, {"press", 500, 500}};
    CHECK_INT(countServiceDue(machines, 2), 1);
}

/*
 * The result is the address of the element with this name.
 */
static void testMachineFound(void)
{
    const struct Machine machines[] = {{"press", 500, 500}, {"drill", 200, 40}};
    CHECK_TRUE(getMachineWithName(machines, 2, "drill") == &machines[1]);
}

/*
 * For an unknown name the result is NULL.
 */
static void testMachineNotFound(void)
{
    const struct Machine machines[] = {{"press", 500, 500}, {"drill", 200, 40}};
    CHECK_TRUE(getMachineWithName(machines, 2, "lathe") == NULL);
}

int main(void)
{
    // run every test
    testAddHours();
    testServiceNotDue();
    testServiceDue();
    testCountServiceDue();
    testMachineFound();
    testMachineNotFound();

    // tell the result
    return testResult();
}
