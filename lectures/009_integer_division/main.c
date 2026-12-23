#include <stdio.h>

int main(void)
{
    // the size of a box is in eggs
    const int eggCount = 100;
    const int boxSize = 6;
    const int fullBoxCount = eggCount / boxSize;
    const int looseEggCount = eggCount % boxSize;
    printf("%d boxes, %d eggs left\n", fullBoxCount, looseEggCount);
    return 0;
}
