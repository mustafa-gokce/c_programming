#include <stdio.h>

int main(void)
{
    // the row of the times table
    const int row = 7;

    // count from 1 to 10
    for (int number = 1; number <= 10; ++number) {
        printf("%4d", row * number);
    }
    printf("\n");
    return 0;
}
