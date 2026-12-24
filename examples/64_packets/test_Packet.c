#include <stddef.h>

#include "Packet.h"
#include "testing.h"

/*
 * Add three packets: 400 is first, 60 in the middle, 1500 last.
 */
static void addThree(struct Packet **first)
{
    CHECK_TRUE(addFront(first, 1500));
    CHECK_TRUE(addFront(first, 60));
    CHECK_TRUE(addFront(first, 400));
}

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

/*
 * The first packet can be removed.
 */
static void testRemoveFirst(void)
{
    struct Packet *first = NULL;
    addThree(&first);
    CHECK_TRUE(removePacket(&first, 400));
    CHECK_INT(1560, getTotalSize(first));
    freePackets(&first);
}

/*
 * A packet in the middle can be removed.
 */
static void testRemoveMiddle(void)
{
    struct Packet *first = NULL;
    addThree(&first);
    CHECK_TRUE(removePacket(&first, 60));
    CHECK_INT(1900, getTotalSize(first));
    freePackets(&first);
}

/*
 * The last packet can be removed.
 */
static void testRemoveLast(void)
{
    struct Packet *first = NULL;
    addThree(&first);
    CHECK_TRUE(removePacket(&first, 1500));
    CHECK_INT(460, getTotalSize(first));
    freePackets(&first);
}

/*
 * A size that is not there removes nothing.
 */
static void testRemoveNone(void)
{
    struct Packet *first = NULL;
    addThree(&first);
    CHECK_TRUE(!removePacket(&first, 100));
    CHECK_INT(1960, getTotalSize(first));
    freePackets(&first);
}

int main(void)
{
    // run the tests
    testThreePackets();
    testAddFront();
    testFreePackets();
    testRemoveFirst();
    testRemoveMiddle();
    testRemoveLast();
    testRemoveNone();

    // the counts and the exit code
    return testResult();
}
