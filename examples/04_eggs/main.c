#include <stdio.h>

int main(void)
{
    // the size of a box is in eggs
    const int boxSize = 6;
    int eggs = 0;

    // ask, and calculate with a number
    printf("How many eggs? ");
    if (scanf("%d", &eggs) == 1) {
        const int fullBoxes = eggs / boxSize;
        const int eggsLeft = eggs % boxSize;
        printf("%d boxes, %d eggs left\n", fullBoxes, eggsLeft);
    } else {
        printf("That is not a number.\n");
    }
    return 0;
}
