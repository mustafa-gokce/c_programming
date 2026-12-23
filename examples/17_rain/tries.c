#include <stdio.h>

int main(void)
{
    // 0 until a number is read
    int number = 0;

    // three tries, from 1 to 10
    for (int tries = 0; tries < 3; ++tries) {
        printf("A number from 1 to 10:\n");
        if (scanf("%d", &number) != 1) {
            fprintf(stderr, "That is not a number.\n");
            break;
        }
        if (number < 1 || number > 10) {
            printf("Only 1 to 10.\n");
            continue;
        }
        printf("You chose %d.\n", number);
        return 0;
    }

    // no good number
    return 1;
}
