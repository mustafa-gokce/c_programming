#include <stddef.h>

#include "testing.h"

#include "Packet.h"

/*
 * The total is the size of all three packets.
 */
static void testThreePackets(void)
{
    // connect each packet with the one before
    struct Packet oldest = {1500, NULL};
    struct Packet middle = {60, &oldest};
    const struct Packet newest = {400, &middle};
    CHECK_INT(getTotalSize(&newest), 1960);
}

int main(void)
{
    // run every test
    testThreePackets();

    // tell the result
    return testResult();
}
