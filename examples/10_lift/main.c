#include <stdio.h>

int main(void)
{
    // each person counts as 75 kilograms
    int people = 7;
    const int weight = people * 75;
    printf("weight: %d kg\n", weight);

    // the lift carries 630 kilograms
    const int limit = 630;

    // true gives 1, false gives 0
    printf("== is %d\n", weight == limit);
    printf("!= is %d\n", weight != limit);
    printf("<  is %d\n", weight < limit);
    printf("<= is %d\n", weight <= limit);
    printf(">  is %d\n", weight > limit);
    printf(">= is %d\n", weight >= limit);

    // runs only when it is true
    if (weight > limit) {
        printf("too heavy\n");
    }
    if (weight <= limit) {
        printf("the lift can go\n");
    }
    if (people == 9) {
        printf("one person too many\n");
    }
    return 0;
}
