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

    // expose the total size
    return total;
}

bool addFront(struct Packet **first, const int size)
{
    // memory must be there for a new node
    struct Packet *packet = malloc(sizeof(*packet));
    if (packet == NULL) {
        return false;
    }

    // put it before the old first node
    packet->size = size;
    packet->next = *first;
    *first = packet;

    // the packet is the first one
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

    // empty the list of the caller
    *first = NULL;
}
