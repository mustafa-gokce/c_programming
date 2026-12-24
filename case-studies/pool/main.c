#include <stdio.h>

#include "include/Pool.h"

#define BLOCK_COUNT 4
#define OWNER_SIZE 8

struct Job
{
    int number;             // tells the jobs apart
    int pages;              // pages to print
    double price;           // in euros
    char owner[OWNER_SIZE]; // who sent it
};

int main(void)
{
    // one pool with blocks for jobs
    struct Pool *pool = createPool(sizeof(struct Job), BLOCK_COUNT);
    if (pool == NULL) {
        fprintf(stderr, "no memory for the pool\n");
        return 1;
    }

    // void * becomes struct Job * without a cast
    struct Job *first = takeBlock(pool);
    struct Job *second = takeBlock(pool);
    if (first == NULL || second == NULL) {
        fprintf(stderr, "the pool is empty\n");
        destroyPool(pool);
        return 1;
    }

    // a block is used like any struct
    first->number = 1;
    second->number = 2;
    printf("jobs %d and %d\n", first->number, second->number);

    // count the bytes between the blocks
    const unsigned char *start = (const unsigned char *) first;
    const unsigned char *next = (const unsigned char *) second;
    printf("from first to second: %d bytes\n", (int) (next - start));

    // frees the two taken blocks too
    destroyPool(pool);
    return 0;
}
