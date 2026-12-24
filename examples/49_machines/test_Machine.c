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

/*
 * Only the machines at their interval are counted.
 */
static void testCountServiceDue(void)
{
    const struct Machine machines[] = {{"drill", 200, 40}, {"press", 500, 500}};
    CHECK_INT(1, countServiceDue(machines, 2));
}

/*
 * The answer is the address of the element with this name.
 */
static void testMachineFound(void)
{
    const struct Machine machines[] = {{"press", 500, 500}, {"drill", 200, 40}};
    CHECK_TRUE(getMachineWithName(machines, 2, "drill") == &machines[1]);
}

/*
 * For an unknown name the answer is NULL.
 */
static void testMachineNotFound(void)
{
    const struct Machine machines[] = {{"press", 500, 500}, {"drill", 200, 40}};
    CHECK_TRUE(getMachineWithName(machines, 2, "lathe") == NULL);
}

int main(void)
{
    // run the tests
    testAddHours();
    testServiceNotDue();
    testServiceDue();
    testCountServiceDue();
    testMachineFound();
    testMachineNotFound();

    // the counts and the exit code
    return testResult();
}
