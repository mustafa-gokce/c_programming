#include <stdio.h>

/*
 * Swap two variables of the caller.
 */
static void swap(int *first, int *second);

int main(void)
{
    // swap should change these two
    int left = 1;
    int right = 2;
    printf("main: %d %d\n", left, right);

    // swap gets two addresses
    swap(&left, &right);

    // left and right are swapped now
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
