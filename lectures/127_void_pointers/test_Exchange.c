#include "testing.h"

#include "Exchange.h"

#define NAME_SIZE 16 // room for 15 characters and '\0'

/*
 * A type of more than one member.
 */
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
    // swap two numbers of more than one byte
    int first = 300;
    int second = 70000;
    swapBytes(&first, &second, sizeof(first));
    CHECK_INT(first, 70000);
    CHECK_INT(second, 300);
}

/*
 * Two machines change places with all their members.
 */
static void testSwapMachines(void)
{
    // swap all members with one call
    struct Machine first = {"drill", 200, 40};
    struct Machine second = {"press", 500, 480};
    swapBytes(&first, &second, sizeof(first));

    // the first one must be the press
    CHECK_TEXT(first.name, "press");
    CHECK_INT(first.serviceInterval, 500);
    CHECK_INT(first.timeSinceService, 480);

    // the second one must be the drill
    CHECK_TEXT(second.name, "drill");
    CHECK_INT(second.serviceInterval, 200);
    CHECK_INT(second.timeSinceService, 40);
}

int main(void)
{
    // run every test
    testSwapNumbers();
    testSwapMachines();

    // tell the result
    return testResult();
}
