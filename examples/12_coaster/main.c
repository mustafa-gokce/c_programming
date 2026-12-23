#include <stdbool.h>
#include <stdio.h>

int main(void)
{
    // the height is in centimetres
    int height = 0;
    int answer = 0;

    // ask for the height
    printf("Height in cm? ");
    if (scanf("%d", &height) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // ask for an adult, 1 means yes
    printf("With an adult (1/0)? ");
    if (scanf("%d", &answer) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // each bool is true or false
    const bool isTall = height >= 140;
    const bool isBigEnough = height >= 120;
    const bool isWithAdult = answer == 1;

    // tall, or big enough and not alone
    const bool mayRide = isTall || (isBigEnough && isWithAdult);

    // ! turns the answer around
    if (!mayRide) {
        printf("Sorry, you cannot ride.\n");
    } else {
        printf("Enjoy the ride!\n");
    }
    return 0;
}
