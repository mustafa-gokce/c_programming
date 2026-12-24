#include <stdio.h>

// eight bits, all 1: the number 255
#define MAXIMUM_BYTE 0xFF
// what the bit on the left is worth
#define HIGHEST_VALUE 128

int main(void)
{
    // the number must fit into eight bits
    int number = 0;
    printf("number: ");
    if (scanf("%d", &number) != 1 || number < 0 || number > MAXIMUM_BYTE) {
        fprintf(stderr, "Type 0 to %d.\n", MAXIMUM_BYTE);
        return 1;
    }

    // from left to right, each bit is worth half as much
    for (int value = HIGHEST_VALUE; value > 0; value = value / 2) {
        printf("%d", number / value % 2);
    }

    // the bits stand in one line
    printf("\n");
    return 0;
}
