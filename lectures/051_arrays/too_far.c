#include <stdio.h>

int main(void)
{
    // rain in mm, one value for each day
    int rain[7] = {4, 0, 12, 7, 0, 3, 9};

    // add 1 mm, one day too far
    for (int index = 0; index <= 7; ++index) {
        ++rain[index];
    }

    // print the first and the last day
    printf("first day: %d mm\n", rain[0]);
    printf("last day: %d mm\n", rain[6]);
    return 0;
}
