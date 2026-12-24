#include <limits.h>
#include <stdio.h>

int main(void)
{
    // show the size and the largest value of each type on this computer
    printf("short: %zu bytes, up to %d\n", sizeof(short), SHRT_MAX);
    printf("int: %zu bytes, up to %d\n", sizeof(int), INT_MAX);
    printf("unsigned int: %zu bytes, up to %u\n", sizeof(unsigned int), UINT_MAX);
    printf("long: %zu bytes, up to %ld\n", sizeof(long), LONG_MAX);

    // use 50 GB too many, unsigned cannot go below 0 and goes on at its largest number
    const unsigned int capacity = 100;
    const unsigned int usedSpace = 150;
    printf("unsigned: %u GB free\n", capacity - usedSpace);

    // calculate with int, which can be below 0
    const int freeSpace = (int) capacity - (int) usedSpace;
    printf("int: %d GB free\n", freeSpace);

    // compare two values of the same type
    if (freeSpace < (int) capacity) {
        printf("The disk is in use.\n");
    }

    // keep a price with about 7 digits in a float, and with about 15 in a double
    const float roughPrice = 1234567.89F;
    const double price = 1234567.89;
    printf("float: %zu bytes, %.2f\n", sizeof(float), roughPrice);
    printf("double: %zu bytes, %.2f\n", sizeof(double), price);
    return 0;
}
