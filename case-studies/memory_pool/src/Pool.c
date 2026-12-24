#include "../include/Pool.h"

#include <stdlib.h>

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

/*
 * One pool with its blocks.
 */
struct Pool
{
    unsigned char *blocks;  // one large piece of memory for all blocks
    union Block *firstFree; // the start of the list of free blocks
};

/*
 * Get the size of a block for something of this size.
 * The result is the next multiple of the size of a union Block.
 */
static size_t roundUp(const size_t size)
{
    // get the alignment, any usual type may start at a multiple of it
    const size_t alignment = sizeof(union Block);

    // go up, then cut off the rest with the division
    return (size + alignment - 1) / alignment * alignment;
}

struct Pool *createPool(const size_t size, const int count)
{
    // pool must have memory for its small struct
    struct Pool *pool = malloc(sizeof(*pool));
    if (pool == NULL) {
        return NULL;
    }

    // blocks must have memory, all of them in one piece
    const size_t blockSize = roundUp(size);
    pool->blocks = malloc(count * blockSize);
    if (pool->blocks == NULL) {
        free(pool);
        return NULL;
    }

    // link the blocks, the last one first, so that block 0 is at the front
    pool->firstFree = NULL;
    for (int index = count - 1; index >= 0; --index) {
        // put one block into the list, through void * it needs no cast
        void *address = pool->blocks + index * blockSize;
        union Block *block = address;
        block->next = pool->firstFree;
        pool->firstFree = block;
    }

    // expose the pool, freePool gives its memory back
    return pool;
}

void freePool(struct Pool *pool)
{
    // free the blocks first, because their address is in the struct
    free(pool->blocks);
    free(pool);
}

void *takeBlock(struct Pool *pool)
{
    // pool must have a free block
    union Block *block = pool->firstFree;
    if (block == NULL) {
        return NULL;
    }

    // take it out of the list
    pool->firstFree = block->next;

    // expose the block
    return block;
}

void giveBlock(struct Pool *pool, void *block)
{
    // make it the first free block
    union Block *returned = block;
    returned->next = pool->firstFree;
    pool->firstFree = returned;
}
