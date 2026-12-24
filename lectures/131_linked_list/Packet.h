#ifndef PACKETS_PACKET_H
#define PACKETS_PACKET_H

/*
 * One packet of a linked list.
 */
struct Packet
{
    const int size;      // in bytes
    struct Packet *next; // NULL at the end
};

/*
 * Get the size of all packets of a list.
 */
int getTotalSize(const struct Packet *first);

#endif // PACKETS_PACKET_H
