#include <stdio.h>

int main(void)
{
    // rain in mm, one value for each day
    int rain[7] = {4, 0, 12, 7, 0, 3, 9};

    // the index counts from 0 to 6
    printf("first day: %d mm\n", rain[0]);
    printf("last day: %d mm\n", rain[6]);

    // day 3 has the index 2
    rain[2] = 5;
    printf("day 3: %d mm\n", rain[2]);
    return 0;
}
