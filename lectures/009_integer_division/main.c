#include <stdio.h>

int main(void)
{
    // the size of a box is in eggs
    const int boxSize = 6;

    // answer must be a number
    int eggCount = 0;
    printf("How many eggs? ");
    if (scanf("%d", &eggCount) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }

    // calculate with the number
    const int fullBoxCount = eggCount / boxSize;
    const int looseEggCount = eggCount % boxSize;
    printf("%d boxes, %d eggs left\n", fullBoxCount, looseEggCount);
    return 0;
}
