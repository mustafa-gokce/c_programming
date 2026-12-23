#include <stdio.h>

int main(void)
{
    // the size of a box is in eggs
    const int eggs = 100;
    const int boxSize = 6;
    const int fullBoxes = eggs / boxSize;
    const int eggsLeft = eggs % boxSize;
    printf("%d boxes, %d eggs left\n", fullBoxes, eggsLeft);
    return 0;
}
