#include <stdio.h>

#define MAXIMUM_BYTE 0xFF                      // eight bits, all 1: the number 255
#define HIGHEST_VALUE ((MAXIMUM_BYTE + 1) / 2) // what the bit on the left is worth
#define RANGE_MESSAGE "Type 0 to %d.\n"        // answer to a wrong number

int main(void)
{
    // input must be a number
    int number = 0;
    printf("number: ");
    if (scanf("%d", &number) != 1) {
        fprintf(stderr, RANGE_MESSAGE, MAXIMUM_BYTE);
        return 1;
    }

    // number must fit into eight bits
    if (number < 0 || number > MAXIMUM_BYTE) {
        fprintf(stderr, RANGE_MESSAGE, MAXIMUM_BYTE);
        return 1;
    }

    // print the bits from left to right, each one is worth half as much
    for (int value = HIGHEST_VALUE; value > 0; value = value / 2) {
        printf("%d", number / value % 2);
    }

    // end the line of the bits
    printf("\n");
    return 0;
}
