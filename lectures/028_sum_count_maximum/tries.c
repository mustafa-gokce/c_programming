#include <stdio.h>

int main(void)
{
    // give three tries
    for (int tryCount = 0; tryCount < 3; ++tryCount) {
        // input must be a number
        int number = 0;
        printf("A number from 1 to 10:\n");
        if (scanf("%d", &number) != 1) {
            fprintf(stderr, "That is not a number.\n");
            break;
        }

        // number must be from 1 to 10
        if (number < 1 || number > 10) {
            printf("Only 1 to 10.\n");
            continue;
        }

        // notify the user
        printf("You chose %d.\n", number);
        return 0;
    }

    // tell the system that no number was chosen
    return 1;
}
