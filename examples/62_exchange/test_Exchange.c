#include "Exchange.h"
#include "testing.h"

#define NAME_SIZE 16

struct Machine
{
    char name[NAME_SIZE]; // text for the output
    int serviceInterval;  // hours between two services
    int timeSinceService; // hours since the last service
};

/*
 * Two numbers change places.
 */
static void testSwapNumbers(void)
{
    // both need more than one byte
    int first = 300;
    int second = 70000;
    swapBytes(&first, &second, sizeof(first));
    CHECK_INT(70000, first);
    CHECK_INT(300, second);
}

/*
 * Two machines change places with all their members.
 */
static void testSwapMachines(void)
{
    struct Machine first = {"drill", 200, 40};
    struct Machine second = {"press", 500, 480};
    swapBytes(&first, &second, sizeof(first));

    // the first one is now the press
    CHECK_TEXT("press", first.name);
    CHECK_INT(500, first.serviceInterval);
    CHECK_INT(480, first.timeSinceService);

    // the second one is now the drill
    CHECK_TEXT("drill", second.name);
    CHECK_INT(200, second.serviceInterval);
    CHECK_INT(40, second.timeSinceService);
}

int main(void)
{
    // run the tests
    testSwapNumbers();
    testSwapMachines();

    // the counts and the exit code
    return testResult();
}
