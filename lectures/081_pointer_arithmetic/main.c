#include <stdio.h>

#define PRICE_COUNT 4 // prices in the list

/*
 * Print the size of the pointer that a function gets for an array.
 */
static void printSize(const int *prices);

int main(void)
{
    // prices in cents
    const int prices[PRICE_COUNT] = {250, 120, 399, 80};

    // walk with an index
    for (int index = 0; index < PRICE_COUNT; ++index) {
        printf("index   %d %p\n", prices[index], (const void *) &prices[index]);
    }

    // walk with a pointer, from the first element on
    const int *place = prices;
    for (int index = 0; index < PRICE_COUNT; ++index) {
        printf("pointer %d %p\n", *place, (const void *) place);
        ++place;
    }

    // read the third element in two ways
    printf("prices[2]     %d\n", prices[2]);
    printf("*(prices + 2) %d\n", *(prices + 2));

    // print the size here and in a function
    printf("size in main     %zu\n", sizeof(prices));
    printSize(prices);
    return 0;
}

static void printSize(const int *prices)
{
    printf("size in function %zu\n", sizeof(prices));
}
