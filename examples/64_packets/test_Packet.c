#include <stddef.h>

#include "Packet.h"
#include "testing.h"

/*
 * The total is the size of all three packets.
 */
static void testThreePackets(void)
{
    // each packet points to the one before
    struct Packet oldest = {1500, NULL};
    struct Packet middle = {60, &oldest};
    struct Packet newest = {400, &middle};
    CHECK_INT(1960, getTotalSize(&newest));
}

int main(void)
{
    // run the test
    testThreePackets();

    // the counts and the exit code
    return testResult();
}
