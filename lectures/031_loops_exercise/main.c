#include <stdio.h>

int main(void)
{
    // weekday of day 1, Monday is 1
    const int firstWeekday = 5;
    const int dayCount = 31;
    const int emptyCount = firstWeekday - 1;

    // print the names of the weekdays
    printf("  Mo  Tu  We  Th  Fr  Sa  Su\n");

    // print the empty places before day 1
    for (int place = 0; place < emptyCount; ++place) {
        printf("    ");
    }

    // print the days, and start a new line after each Sunday
    for (int day = 1; day <= dayCount; ++day) {
        printf("%4d", day);
        if ((emptyCount + day) % 7 == 0) {
            printf("\n");
        }
    }

    // end a week that is not full
    if ((emptyCount + dayCount) % 7 != 0) {
        printf("\n");
    }
    return 0;
}
