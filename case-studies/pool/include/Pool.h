#ifndef POOL_POOL_H
#define POOL_POOL_H

#include <stddef.h>

/*
 * Get the size of a block for something of this size.
 * The answer is the next multiple of the size of a union Block.
 */
size_t roundUp(size_t size);

// only Pool.c knows the members
struct Pool;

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

#endif // POOL_POOL_H
