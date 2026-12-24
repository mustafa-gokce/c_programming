#ifndef POOL_POOL_H
#define POOL_POOL_H

#include <stddef.h>

/*
 * Get the size of a block for something of this size.
 * The answer is the next multiple of the size of a union Block.
 */
size_t roundUp(size_t size);

#endif // POOL_POOL_H
