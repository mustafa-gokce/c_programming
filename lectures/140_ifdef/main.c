#include <stdio.h>

#include "Log.h"

#define BREAD_PRICE 250 // price of the bread in cents
#define MILK_PRICE 120  // price of the milk in cents

int main(void)
{
    // add the prices, LOG tells the steps
    LOG("adding the prices");
    const int total = BREAD_PRICE + MILK_PRICE;
    printf("total: %d cents\n", total);
    LOG("done");
    return 0;
}
