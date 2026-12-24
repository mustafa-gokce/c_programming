#include <stdio.h>

#include "Log.h"

// prices in cents
#define BREAD_PRICE 250
#define MILK_PRICE 120

int main(void)
{
    LOG("adding the prices");
    const int total = BREAD_PRICE + MILK_PRICE;
    printf("total: %d cents\n", total);
    LOG("done");
    return 0;
}
