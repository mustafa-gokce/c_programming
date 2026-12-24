#include "../include/Pool.h"

#include <stdlib.h>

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

struct Pool
{
    unsigned char *blocks;  // one large piece of memory for all blocks
    union Block *firstFree; // the start of the list of free blocks
};

/*
 * Get the size of a block for something of this size.
 * The answer is the next multiple of the size of a union Block.
 */
static size_t roundUp(const size_t size)
{
    // any usual type may start at a multiple of this
    const size_t alignment = sizeof(union Block);

    // go up, then cut off the rest with the division
    return (size + alignment - 1) / alignment * alignment;
}

struct Pool *createPool(const size_t size, const int count)
{
    // first the small struct
    struct Pool *pool = malloc(sizeof(*pool));
    if (pool == NULL) {
        return NULL;
    }

    // then all blocks at once, without them the struct is freed too
    const size_t blockSize = roundUp(size);
    pool->blocks = malloc(count * blockSize);
    if (pool->blocks == NULL) {
        free(pool);
        return NULL;
    }

    // the last one first, so that block 0 is at the front
    pool->firstFree = NULL;
    for (int index = count - 1; index >= 0; --index) {
        // through void * the bytes become a block without a cast
        void *address = pool->blocks + index * blockSize;
        union Block *block = address;
        block->next = pool->firstFree;
        pool->firstFree = block;
    }
    return pool;
}

void destroyPool(struct Pool *pool)
{
    // the blocks first, because their address is in the struct
    free(pool->blocks);
    free(pool);
}

void *takeBlock(struct Pool *pool)
{
    // the front of the list, or NULL
    union Block *block = pool->firstFree;
    if (block != NULL) {
        pool->firstFree = block->next;
    }
    return block;
}

void giveBlock(struct Pool *pool, void *block)
{
    // it becomes the first free one
    union Block *returned = block;
    returned->next = pool->firstFree;
    pool->firstFree = returned;
}
