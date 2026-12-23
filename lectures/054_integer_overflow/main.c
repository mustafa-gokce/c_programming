#include <limits.h>
#include <stdio.h>

#define BUS_PRICE 90000   // price of the bus in cents
#define TRIP_PRICE 500000 // price of the trip in cents

int main(void)
{
    // print the largest int of this computer
    printf("largest int: %d\n", INT_MAX);

    // a number of people must be typed in
    int personCount = 0;
    printf("people: ");
    if (scanf("%d", &personCount) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // people must be at least 1, nothing can be divided by 0
    if (personCount < 1) {
        fprintf(stderr, "At least 1 person.\n");
        return 1;
    }

    // print what each one pays for the bus
    printf("bus for each: %d\n", BUS_PRICE / personCount);

    // calculate the price of all trips, it may be too large for int
    const long long total = (long long) TRIP_PRICE * personCount;
    printf("all trips: %lld\n", total);
    return 0;
}
