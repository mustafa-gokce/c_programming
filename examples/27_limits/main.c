#include <limits.h>
#include <stdio.h>

// prices in cents
#define BUS_PRICE 90000
#define TRIP_PRICE 500000

int main(void)
{
    // the largest int of this computer
    printf("largest int: %d\n", INT_MAX);

    // the number of people is typed in
    int people = 0;
    printf("people: ");
    if (scanf("%d", &people) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // nothing can be divided by 0
    if (people < 1) {
        fprintf(stderr, "At least 1 person.\n");
        return 1;
    }

    // all share the price of the bus
    printf("bus for each: %d\n", BUS_PRICE / people);

    // the sum may be too large for int
    const long long total = (long long) TRIP_PRICE * people;
    printf("all trips: %lld\n", total);
    return 0;
}
