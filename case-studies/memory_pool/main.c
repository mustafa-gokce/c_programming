#include <stdio.h>

#include "include/Pool.h"

#define BLOCK_COUNT 4 // blocks in the pool
#define OWNER_SIZE 8  // room for 7 characters and '\0'

#define EMPTY_MESSAGE "The pool is empty.\n" // answer when no block is free

/*
 * One job for the printer.
 * Only the number is used, the other members give the job the size of a real one.
 */
struct Job
{
    int number;             // tells the jobs apart
    int pageCount;          // pages to print
    double price;           // in euros
    char owner[OWNER_SIZE]; // who sent it
};

int main(void)
{
    // pool must have memory
    struct Pool *pool = createPool(sizeof(struct Job), BLOCK_COUNT);
    if (pool == NULL) {
        fprintf(stderr, "Not enough memory.\n");
        return 1;
    }

    // first job must get a block, void * becomes struct Job * without a cast
    struct Job *first = takeBlock(pool);
    if (first == NULL) {
        fprintf(stderr, EMPTY_MESSAGE);
        freePool(pool);
        return 1;
    }

    // second job must get a block too
    struct Job *second = takeBlock(pool);
    if (second == NULL) {
        fprintf(stderr, EMPTY_MESSAGE);
        freePool(pool);
        return 1;
    }

    // use the blocks like any struct
    first->number = 1;
    second->number = 2;
    printf("jobs %d and %d\n", first->number, second->number);

    // count the bytes between the blocks
    const unsigned char *start = (const unsigned char *) first;
    const unsigned char *next = (const unsigned char *) second;
    printf("from first to second: %d bytes\n", (int) (next - start));

    // free the two taken blocks together with the pool
    freePool(pool);
    return 0;
}
