#include <stdio.h>

#define PRICE_COUNT 4 // the prices in the list

int main(void)
{
    // amounts in cents
    int shipping = 490;
    int prices[PRICE_COUNT] = {250, 120, 400, 220};

    // print the address of one variable
    printf("shipping  %p\n", (void *) &shipping);

    // print the address of each element
    for (int index = 0; index < PRICE_COUNT; ++index) {
        printf("prices[%d] %p\n", index, (void *) &prices[index]);
    }
    return 0;
}
