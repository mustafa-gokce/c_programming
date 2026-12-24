#ifndef PACKETS_PACKET_H
#define PACKETS_PACKET_H

#include <stdbool.h>

/*
 * One packet of a linked list.
 */
struct Packet
{
    int size;            // in bytes
    struct Packet *next; // NULL at the end
};

/*
 * Get the size of all packets of a list.
 */
int getTotalSize(const struct Packet *first);

/*
 * Add a new packet at the front of a list.
 * Without memory the result is false.
 */
bool addFront(struct Packet **first, int size);

/*
 * Remove the first packet of this size and free it.
 * Without such a packet the result is false.
 */
bool removePacket(struct Packet **first, int size);

/*
 * Free the packets that addFront made.
 * The list is empty after that.
 */
void freePackets(struct Packet **first);

#endif // PACKETS_PACKET_H
