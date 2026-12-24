#ifndef POOL_POOL_H
#define POOL_POOL_H

#include <stddef.h>

// only Pool.c knows the members
struct Pool;

// what giveBlock found out
enum GiveType {
    GIVE_DONE = 0, // the block is free again
    GIVE_FOREIGN,  // not the start of a block of this pool
    GIVE_TWICE     // the block is free already
};

/*
 * Create a pool of count blocks, each with room for size bytes.
 * Both numbers are at least 1.
 * Without memory the result is NULL.
 * The caller frees the pool with destroyPool.
 */
struct Pool *createPool(size_t size, int count);

/*
 * Free all blocks and the pool itself.
 */
void destroyPool(struct Pool *pool);

/*
 * Take a free block, NULL when none is free.
 * The block belongs to the pool.
 * destroyPool frees it too.
 */
void *takeBlock(struct Pool *pool);

/*
 * Give a block of this pool back.
 * The answer says whether it worked.
 * A wrong address changes nothing.
 */
enum GiveType giveBlock(struct Pool *pool, void *block);

#endif // POOL_POOL_H
