#include <stdio.h>

#define BLOCK_COUNT 4 // blocks in the pool

/*
 * One job for the printer.
 * Its members are not used here, they give the job the size of a real one.
 */
struct Job
{
    int number;    // tells the jobs apart
    int pageCount; // pages to print
    double price;  // in euros
};

/*
 * One block with its place in the free list.
 */
struct Block
{
    struct Block *next; // the next free block
    struct Job job;     // what the block is for
};

static struct Block blocks[BLOCK_COUNT] = {0}; // all blocks of the pool, no malloc
static struct Block *firstFree = NULL;         // the start of the list of free blocks

/*
 * Put all blocks into the free list.
 */
static void startPool(void);

/*
 * Take the first free block.
 * The result is NULL when the pool is empty.
 */
static struct Block *takeBlock(void);

/*
 * Give a block back, it becomes the first free one.
 */
static void giveBlock(struct Block *block);

int main(void)
{
    // start with every block free
    startPool();

    // take two blocks for two jobs
    struct Block *first = takeBlock();
    const struct Block *second = takeBlock();
    printf("first is block %d\n", (int) (first - blocks));
    printf("second is block %d\n", (int) (second - blocks));

    // give the first block back, the next take gets it again
    giveBlock(first);
    const struct Block *third = takeBlock();
    printf("third is block %d\n", (int) (third - blocks));

    // show the sizes, the pointer makes each block larger
    printf("a job has %zu bytes\n", sizeof(struct Job));
    printf("a block has %zu bytes\n", sizeof(struct Block));
    return 0;
}

static void startPool(void)
{
    // put the last one in first, so that block 0 is at the front
    for (int index = BLOCK_COUNT - 1; index >= 0; --index) {
        giveBlock(&blocks[index]);
    }
}

static struct Block *takeBlock(void)
{
    // pool must have a free block
    struct Block *block = firstFree;
    if (block == NULL) {
        return NULL;
    }

    // take it out of the list
    firstFree = block->next;

    // expose the block
    return block;
}

static void giveBlock(struct Block *block)
{
    block->next = firstFree;
    firstFree = block;
}
