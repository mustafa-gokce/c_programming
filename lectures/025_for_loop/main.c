#include <stdio.h>

int main(void)
{
    // print one row for each times table
    for (int row = 1; row <= 10; ++row) {
        // count from 1 to 10
        for (int number = 1; number <= 10; ++number) {
            printf("%4d", row * number);
        }
        printf("\n");
    }
    return 0;
}
