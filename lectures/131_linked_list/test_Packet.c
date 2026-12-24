#include <stddef.h>

#include "testing.h"

#include "Packet.h"

/*
 * One size to remove from three packets, and what must be left.
 */
struct RemoveCase
{
    const int size;      // size of the packet to remove
    const bool removed;  // result that must come back
    const int totalSize; // size of all packets that stay
};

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

/*
 * Every packet can be removed, and a size that is not there removes nothing.
 */
static void testRemove(void)
{
    // 400 is first, 60 in the middle, 1500 last, and no packet has 100
    const struct RemoveCase cases[] = {
        {400, true, 1560},
        {60, true, 1900},
        {1500, true, 460},
        {100, false, 1960},
    };

    // iterate over cases, each one gets a list of its own
    const int caseCount = (int) (sizeof(cases) / sizeof(cases[0]));
    for (int index = 0; index < caseCount; ++index) {
        struct Packet *first = NULL;
        addThree(&first);
        CHECK_TRUE(removePacket(&first, cases[index].size) == cases[index].removed);
        CHECK_INT(getTotalSize(first), cases[index].totalSize);
        freePackets(&first);
    }
}

int main(void)
{
    // run every test
    testThreePackets();
    testAddFront();
    testFreePackets();
    testRemove();

    // tell the result
    return testResult();
}
