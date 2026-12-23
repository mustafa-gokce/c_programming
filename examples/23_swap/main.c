#include <stdio.h>

void swap(int first, int second)
{
    // exchange the two values
    const int old = first;
    first = second;
    second = old;

    // the values are swapped here
    printf("swap: %d %d\n", first, second);
}

int main(void)
{
    // swap should change these two
    int left = 1;
    int right = 2;
    printf("main: %d %d\n", left, right);

    // swap gets copies of the values
    swap(left, right);

    // left and right did not change
    printf("main: %d %d\n", left, right);
    return 0;
}
