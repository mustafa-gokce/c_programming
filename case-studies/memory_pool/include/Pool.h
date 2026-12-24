#ifndef POOL_POOL_H
#define POOL_POOL_H

#include <stddef.h>

// only Pool.c knows the members
struct Pool;

/*
 * What giveBlock found out.
 */
enum GiveType {
    GIVE_DONE = 0,    // the block is free again
    GIVE_FOREIGN = 1, // not the start of a block of this pool
    GIVE_TWICE = 2,   // the block is free already
};

/*
 * Create a pool of count blocks, each with room for size bytes.
 * Both numbers are at least 1.
 * Without memory the result is NULL.
 * The caller frees the pool with freePool.
 */
struct Pool *createPool(size_t size, int count);

/*
 * Free all blocks and the pool itself.
 */
void freePool(struct Pool *pool);

/*
 * Take a free block.
 * The result is NULL when none is free.
 * The block belongs to the pool.
 * The caller frees it together with the pool.
 */
void *takeBlock(struct Pool *pool);

/*
 * Give a block of this pool back.
 * The result says whether it worked.
 * A wrong address changes nothing.
 */
enum GiveType giveBlock(struct Pool *pool, void *block);

#endif // POOL_POOL_H
