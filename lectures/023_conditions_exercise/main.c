#include <stdbool.h>
#include <stdio.h>

/*
 * Check whether the bag is heavier than 8 kg.
 */
bool isTooHeavy(int weight);

/*
 * Check whether the three sides together are more than 115 cm.
 */
bool isTooLarge(int length, int width, int height);

int main(void)
{
    // weight in kilograms must be a number
    int weight = 0;
    printf("Weight in kg? ");
    if (scanf("%d", &weight) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // length in centimetres must be a number
    int length = 0;
    printf("Length in cm? ");
    if (scanf("%d", &length) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // width in centimetres must be a number
    int width = 0;
    printf("Width in cm? ");
    if (scanf("%d", &width) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // height in centimetres must be a number
    int height = 0;
    printf("Height in cm? ");
    if (scanf("%d", &height) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // check the limits, 8 kg and 115 cm
    if (isTooHeavy(weight)) {
        printf("Too heavy.\n");
    } else if (isTooLarge(length, width, height)) {
        printf("Too large.\n");
    } else {
        printf("Yes, you can take it.\n");
    }
    return 0;
}

bool isTooHeavy(const int weight)
{
    // expose whether the weight is above the limit
    return weight > 8;
}

bool isTooLarge(const int length, const int width, const int height)
{
    // add up the three sides
    const int sideSum = length + width + height;

    // expose whether the sum is above the limit
    return sideSum > 115;
}
