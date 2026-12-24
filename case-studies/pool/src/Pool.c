#include "../include/Pool.h"

// the largest usual types, all in one place
union Largest
{
    long long number;       // the largest whole number
    long double decimal;    // the largest number with a point
    void *pointer;          // an address of data
    void (*function)(void); // an address of a function
};

union Block
{
    union Block *next;     // while free: the next one
    union Largest largest; // while taken: room for any type
};

size_t roundUp(const size_t size)
{
    // any usual type may start at a multiple of this
    const size_t alignment = sizeof(union Block);

    // go up, then cut off the rest with the division
    return (size + alignment - 1) / alignment * alignment;
}
