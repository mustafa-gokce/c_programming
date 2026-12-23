#include <stdio.h>

int main(void)
{
    // start every number at 0, no rain is below 0
    int dayCount = 0;
    int sum = 0;
    int largest = 0;
    int rain = 0;

    // read the rain of each day
    printf("Rain in mm, -1 ends:\n");
    while (scanf("%d", &rain) == 1 && rain >= 0) {
        ++dayCount;
        sum = sum + rain;
        if (rain > largest) {
            largest = rain;
        }
    }

    // show the days, the sum and the wettest day
    printf("days: %d\n", dayCount);
    printf("sum: %d mm\n", sum);
    printf("wettest: %d mm\n", largest);
    return 0;
}
