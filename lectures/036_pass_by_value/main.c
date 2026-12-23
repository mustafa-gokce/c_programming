#include <stdio.h>

/*
 * Swap two variables of the caller.
 */
static void swap(int *first, int *second);

int main(void)
{
    // show the two values that swap should change
    int left = 1;
    int right = 2;
    printf("main: %d %d\n", left, right);

    // call swap, it gets two addresses
    swap(&left, &right);

    // show that left and right are swapped
    printf("main: %d %d\n", left, right);
    return 0;
}

static void swap(int *first, int *second)
{
    // exchange the two values
    const int old = *first;
    *first = *second;
    *second = old;
}
