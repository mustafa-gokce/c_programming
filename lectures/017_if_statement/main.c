#include <stdio.h>

int main(void)
{
    // calculate the weight, each person counts as 75 kilograms
    const int personCount = 7;
    const int weight = personCount * 75;
    printf("weight: %d kg\n", weight);

    // the lift carries 630 kilograms, enough for 8 people but not for 9
    const int limit = 630;

    // show each comparison, true gives 1 and false gives 0
    printf("== is %d\n", weight == limit);
    printf("!= is %d\n", weight != limit);
    printf("<  is %d\n", weight < limit);
    printf("<= is %d\n", weight <= limit);
    printf(">  is %d\n", weight > limit);
    printf(">= is %d\n", weight >= limit);

    // above the limit the lift must stay
    if (weight > limit) {
        printf("too heavy\n");
    }

    // at the limit or below it the lift can go
    if (weight <= limit) {
        printf("the lift can go\n");
    }

    // 8 people weigh 600 kilograms, a ninth one would be too heavy
    if (personCount == 8) {
        printf("the lift is full\n");
    }
    return 0;
}
