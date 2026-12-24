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

/*
 * A new packet is the first one of the list.
 */
static void testAddFront(void)
{
    // add two packets to an empty list
    struct Packet *first = NULL;
    CHECK_TRUE(addFront(&first, 1500));
    CHECK_TRUE(addFront(&first, 60));

    // both are there, the newest in front
    CHECK_INT(1560, getTotalSize(first));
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
    // run the tests
    testThreePackets();
    testAddFront();
    testFreePackets();

    // the counts and the exit code
    return testResult();
}
