#include <stdio.h>

int main(void)
{
    // the size of a box is in eggs
    const int boxSize = 6;

    // ask, and calculate with a number
    int eggCount = 0;
    printf("How many eggs? ");
    if (scanf("%d", &eggCount) == 1) {
        const int fullBoxCount = eggCount / boxSize;
        const int looseEggCount = eggCount % boxSize;
        printf("%d boxes, %d eggs left\n", fullBoxCount, looseEggCount);
    } else {
        printf("That is not a number.\n");
    }
    return 0;
}
