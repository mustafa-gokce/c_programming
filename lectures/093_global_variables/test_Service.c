#include "testing.h"

#include "Service.h"
#include "Table.h"

/*
 * A machine that is due counts until it gets its service.
 */
static void testServiceDue(void)
{
    // only the saw has reached its interval
    CHECK_INT(countServiceDue(), 1);

    // the saw is the third machine of the table
    serviceMachine(&machines[2]);
    CHECK_INT(countServiceDue(), 0);
}

int main(void)
{
    // run every test
    testServiceDue();

    // tell the result
    return testResult();
}
