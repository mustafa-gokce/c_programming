#include "Packet.h"

#include <stdlib.h>

int getTotalSize(const struct Packet *first)
{
    // follow next until NULL
    int total = 0;
    const struct Packet *packet = first;
    while (packet != NULL) {
        total += packet->size;
        packet = packet->next;
    }
    return total;
}

bool addFront(struct Packet **first, const int size)
{
    // a new node on the heap
    struct Packet *packet = malloc(sizeof(*packet));
    if (packet == NULL) {
        return false;
    }

    // put it before the old first node
    packet->size = size;
    packet->next = *first;
    *first = packet;
    return true;
}

bool removePacket(struct Packet **first, const int size)
{
    // find the packet and the pointer to it
    struct Packet **link = first;
    struct Packet *packet = *first;
    while (packet != NULL && packet->size != size) {
        link = &packet->next;
        packet = packet->next;
    }

    // no packet of this size
    if (packet == NULL) {
        return false;
    }

    // change this one pointer, then free
    *link = packet->next;
    free(packet);
    return true;
}

void freePackets(struct Packet **first)
{
    // free one node after the other
    struct Packet *packet = *first;
    while (packet != NULL) {
        // read next while the node exists
        struct Packet *next = packet->next;
        free(packet);
        packet = next;
    }

    // the pointer of the caller
    *first = NULL;
}
