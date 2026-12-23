#include <stdio.h>

#define DAY_COUNT 7 // days of the week

/*
 * Print one sign for each mm of rain, then the number.
 */
static void printBar(int length, char sign);

int main(void)
{
    // rain in mm, one value for each day
    const int rain[DAY_COUNT] = {4, 0, 12, 7, 0, 3, 9};

    // print the number of days, all bytes divided by the bytes of one element
    printf("days: %zu\n", sizeof(rain) / sizeof(rain[0]));

    // print one bar for each day
    for (int index = 0; index < DAY_COUNT; ++index) {
        printBar(rain[index], '#');
    }
    return 0;
}

static void printBar(const int length, const char sign)
{
    // print one sign for each mm
    for (int place = 0; place < length; ++place) {
        printf("%c", sign);
    }

    // print the number after the bar
    printf(" %d\n", length);
}
