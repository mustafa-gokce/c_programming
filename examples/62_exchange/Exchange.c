#include "Exchange.h"

void swapBytes(void *first, void *second, const size_t size)
{
    // read and write both as bytes
    unsigned char *firstBytes = first;
    unsigned char *secondBytes = second;

    // swap one byte after the other
    for (size_t index = 0; index < size; ++index) {
        const unsigned char byte = firstBytes[index];
        firstBytes[index] = secondBytes[index];
        secondBytes[index] = byte;
    }
}
