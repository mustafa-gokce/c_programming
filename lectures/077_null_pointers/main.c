#include <stdio.h>

#include "Values.h"

#define PRICE_COUNT 4 // the number of prices in the list

int main(void)
{
    // a list of prices in euros
    const int prices[PRICE_COUNT] = {12, 30, 8, 25};

    // price must be in the list, NULL points to no element
    const int *place = getValuePlace(prices, PRICE_COUNT, 50);
    if (place == NULL) {
        printf("not found\n");
        return 0;
    }

    // print the price that was found
    printf("found %d\n", *place);
    return 0;
}
