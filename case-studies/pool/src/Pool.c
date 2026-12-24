#include "../include/Pool.h"

#include <stdbool.h>
#include <stdint.h>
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
    bool *taken;            // for each block: is it taken?
    size_t blockSize;       // bytes of one block
    int count;              // number of blocks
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

/*
 * Get the distance in bytes from the first block to an address.
 * An address in front of the blocks gives a very large number.
 */
static size_t getOffset(const struct Pool *pool, const void *address)
{
    // C can subtract any two whole numbers, but not any two pointers
    return (size_t) ((uintptr_t) address - (uintptr_t) pool->blocks);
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

    // calloc sets all bytes to zero, so no block is taken
    pool->taken = calloc(count, sizeof(*pool->taken));
    if (pool->taken == NULL) {
        free(pool->blocks);
        free(pool);
        return NULL;
    }
    pool->blockSize = blockSize;
    pool->count = count;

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
    // the arrays first, because their addresses are in the struct
    free(pool->taken);
    free(pool->blocks);
    free(pool);
}

void *takeBlock(struct Pool *pool)
{
    // the front of the list, or NULL
    union Block *block = pool->firstFree;
    if (block != NULL) {
        pool->firstFree = block->next;
        pool->taken[getOffset(pool, block) / pool->blockSize] = true;
    }
    return block;
}

enum GiveType giveBlock(struct Pool *pool, void *block)
{
    // behind the blocks or inside one: not a start
    const size_t offset = getOffset(pool, block);
    if (offset >= pool->count * pool->blockSize || offset % pool->blockSize != 0) {
        return GIVE_FOREIGN;
    }

    // a free block must not come into the list again
    const size_t index = offset / pool->blockSize;
    if (!pool->taken[index]) {
        return GIVE_TWICE;
    }
    pool->taken[index] = false;

    // it becomes the first free one
    union Block *returned = block;
    returned->next = pool->firstFree;
    pool->firstFree = returned;
    return GIVE_DONE;
}
