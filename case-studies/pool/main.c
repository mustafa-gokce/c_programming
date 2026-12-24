#include <stdio.h>

#define BLOCK_COUNT 4

struct Job
{
    int number;   // tells the jobs apart
    int pages;    // pages to print
    double price; // in euros
};

struct Block
{
    struct Block *next; // the next free block
    struct Job job;     // what the block is for
};

// all blocks of the pool, no malloc
static struct Block blocks[BLOCK_COUNT] = {0};

// the start of the list of free blocks
static struct Block *firstFree = NULL;

/*
 * Put all blocks into the free list.
 */
static void startPool(void);

/*
 * Take the first free block, the answer is NULL when the pool is empty.
 */
static struct Block *takeBlock(void);

/*
 * Give a block back, it becomes the first free one.
 */
static void giveBlock(struct Block *block);

int main(void)
{
    startPool();

    // two jobs need two blocks
    struct Block *first = takeBlock();
    struct Block *second = takeBlock();
    printf("first is block %d\n", (int) (first - blocks));
    printf("second is block %d\n", (int) (second - blocks));

    // the block that came back is taken again
    giveBlock(first);
    struct Block *third = takeBlock();
    printf("third is block %d\n", (int) (third - blocks));

    // the pointer makes each block larger
    printf("a job has %zu bytes\n", sizeof(struct Job));
    printf("a block has %zu bytes\n", sizeof(struct Block));
    return 0;
}

static void startPool(void)
{
    // the last one first, so that block 0 is at the front
    for (int index = BLOCK_COUNT - 1; index >= 0; --index) {
        giveBlock(&blocks[index]);
    }
}

static struct Block *takeBlock(void)
{
    struct Block *block = firstFree;
    if (block != NULL) {
        firstFree = block->next;
    }
    return block;
}

static void giveBlock(struct Block *block)
{
    block->next = firstFree;
    firstFree = block;
}
