#include "../include/Pool.h"

/*
 * The largest usual types, all in one place.
 */
union Largest
{
    long long number;       // the largest whole number
    long double decimal;    // the largest number with a point
    void *pointer;          // an address of data
    void (*function)(void); // an address of a function
};

/*
 * One block, free or taken.
 */
union Block
{
    union Block *next;     // while free: the next one
    union Largest largest; // while taken: aligned for any usual type
};

size_t roundUp(const size_t size)
{
    // get the alignment, any usual type may start at a multiple of it
    const size_t alignment = sizeof(union Block);

    // go up, then cut off the rest with the division
    return (size + alignment - 1) / alignment * alignment;
}
