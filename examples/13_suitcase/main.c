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
    // kilograms and centimetres
    int weight = 0;
    int length = 0;
    int width = 0;
    int height = 0;

    // ask for the weight
    printf("Weight in kg? ");
    if (scanf("%d", &weight) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // ask for the length
    printf("Length in cm? ");
    if (scanf("%d", &length) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // ask for the width
    printf("Width in cm? ");
    if (scanf("%d", &width) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // ask for the height
    printf("Height in cm? ");
    if (scanf("%d", &height) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // at most 8 kg and 115 cm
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
    return weight > 8;
}

bool isTooLarge(const int length, const int width, const int height)
{
    // add up the three sides
    const int sideSum = length + width + height;
    return sideSum > 115;
}
