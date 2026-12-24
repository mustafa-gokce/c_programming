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

/*
 * A new packet is the first one of the list.
 */
static void testAddFront(void)
{
    // add two packets to an empty list
    struct Packet *first = NULL;
    CHECK_TRUE(addFront(&first, 1500));
    CHECK_TRUE(addFront(&first, 60));

    // both must be there, the newest in front
    CHECK_INT(getTotalSize(first), 1560);
    CHECK_TRUE(first != NULL && first->size == 60);
    freePackets(&first);
}

/*
 * A freed list is empty.
 */
static void testFreePackets(void)
{
    struct Packet *first = NULL;
    CHECK_TRUE(addFront(&first, 400));
    freePackets(&first);
    CHECK_TRUE(first == NULL);
}

int main(void)
{
    // run every test
    testThreePackets();
    testAddFront();
    testFreePackets();

    // tell the result
    return testResult();
}
