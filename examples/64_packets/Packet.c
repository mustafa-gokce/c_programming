#include "Packet.h"

#include <stddef.h>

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
