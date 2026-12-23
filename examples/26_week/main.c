#include <stdio.h>

#define DAY_COUNT 7

/*
 * Print one sign for each mm of rain, then the number.
 */
static void printBar(int length, char sign);

int main(void)
{
    // rain in mm, one value for each day
    int rain[DAY_COUNT] = {4, 0, 12, 7, 0, 3, 9};

    // all bytes, divided by the bytes of one element
    printf("days: %zu\n", sizeof(rain) / sizeof(rain[0]));

    // one bar for each day
    for (int index = 0; index < DAY_COUNT; ++index) {
        printBar(rain[index], '#');
    }
    return 0;
}

static void printBar(const int length, const char sign)
{
    // one sign for each mm
    for (int place = 0; place < length; ++place) {
        printf("%c", sign);
    }

    // the number after the bar
    printf(" %d\n", length);
}
