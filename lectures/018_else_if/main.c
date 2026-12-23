#include <stdio.h>

int main(void)
{
    // the weight of the letter in grams
    const int weight = 20;
    printf("weight: %d g\n", weight);

    // choose the price, only the first true condition counts
    if (weight <= 20) {
        printf("price: 1 euro\n");
    } else if (weight <= 50) {
        printf("price: 2 euros\n");
    } else if (weight <= 500) {
        printf("price: 4 euros\n");
    } else {
        printf("too heavy\n");
    }
    return 0;
}
