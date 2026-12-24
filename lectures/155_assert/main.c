#include <stdio.h>

#include "Discount.h"
#include "Number.h"

#define ARGUMENT_COUNT 2 // the program and one number

int main(int argc, char *argv[])
{
    // percent must be given
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "Usage: %s PERCENT\n", argv[0]);
        return 1;
    }

    // percent must be a number
    int percent = 0;
    if (!readNumber(argv[1], &percent)) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // percent must be in its range, a user may type anything
    if (percent < 0 || percent > PERCENT_OF_ALL) {
        fprintf(stderr, "Only 0 to 100 percent.\n");
        return 1;
    }

    // show the price in cents
    const int price = 2000;
    printf("price: %d cents\n", getReducedPrice(price, percent));
    return 0;
}
