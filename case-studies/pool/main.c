#include <stdio.h>

#define BLOCK_COUNT 4

struct Job
{
    int number;   // tells the jobs apart
    int pages;    // pages to print
    double price; // in euros
};

union Block
{
    union Block *next; // while free: the next one
    struct Job job;    // while taken: the job
};

// all blocks of the pool, no malloc
static union Block blocks[BLOCK_COUNT] = {0};

// the start of the list of free blocks
static union Block *firstFree = NULL;

/*
 * Put all blocks into the free list.
 */
static void startPool(void);

/*
 * Take the first free block, the answer is NULL when the pool is empty.
 */
static union Block *takeBlock(void);

/*
 * Give a block back, it becomes the first free one.
 */
static void giveBlock(union Block *block);

int main(void)
{
    startPool();

    // two jobs need two blocks
    union Block *first = takeBlock();
    union Block *second = takeBlock();
    printf("first is block %d\n", (int) (first - blocks));
    printf("second is block %d\n", (int) (second - blocks));

    // the block that came back is taken again
    giveBlock(first);
    union Block *third = takeBlock();
    printf("third is block %d\n", (int) (third - blocks));

    // the larger member sets the size
    printf("a job has %zu bytes\n", sizeof(struct Job));
    printf("a block has %zu bytes\n", sizeof(union Block));
    return 0;
}

static void startPool(void)
{
    // the last one first, so that block 0 is at the front
    for (int index = BLOCK_COUNT - 1; index >= 0; --index) {
        giveBlock(&blocks[index]);
    }
}

static union Block *takeBlock(void)
{
    union Block *block = firstFree;
    if (block != NULL) {
        firstFree = block->next;
    }
    return block;
}

static void giveBlock(union Block *block)
{
    block->next = firstFree;
    firstFree = block;
}
