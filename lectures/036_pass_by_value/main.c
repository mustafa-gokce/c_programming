#include <stdio.h>

void swap(int first, int second)
{
    // exchange the two values
    const int old = first;
    first = second;
    second = old;

    // show that the values are swapped here
    printf("swap: %d %d\n", first, second);
}

int main(void)
{
    // show the two values that swap should change
    int left = 1;
    int right = 2;
    printf("main: %d %d\n", left, right);

    // call swap, it gets copies of the values
    swap(left, right);

    // show that left and right did not change
    printf("main: %d %d\n", left, right);
    return 0;
}
