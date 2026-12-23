#include <stdbool.h>
#include <stdio.h>

int main(void)
{
    // height in centimetres must be a number
    int height = 0;
    printf("Height in cm? ");
    if (scanf("%d", &height) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // answer must be a number, 1 means yes
    int answer = 0;
    printf("With an adult (1/0)? ");
    if (scanf("%d", &answer) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // each bool is true or false
    const bool tall = height >= 140;
    const bool bigEnough = height >= 120;
    const bool accompanied = answer == 1;

    // rider must be tall, or big enough and not alone
    const bool allowed = tall || (bigEnough && accompanied);
    if (!allowed) {
        printf("Sorry, you cannot ride.\n");
    } else {
        printf("Enjoy the ride!\n");
    }
    return 0;
}
