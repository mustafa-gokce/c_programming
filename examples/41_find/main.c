#include <stdio.h>

#include "Values.h"

// the number of prices in the list
#define PRICE_COUNT 4

int main(void)
{
    // a list of prices in euros
    const int prices[PRICE_COUNT] = {12, 30, 8, 25};

    // search for a price that is not there
    const int *place = getValuePlace(prices, PRICE_COUNT, 50);

    // NULL points to no element
    if (place == NULL) {
        printf("not found\n");
        return 0;
    }
    printf("found %d\n", *place);
    return 0;
}
