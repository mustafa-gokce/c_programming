#include <stdio.h>

int main(void)
{
    int eggs = 100;
    int boxSize = 6;
    int boxes = eggs / boxSize;
    int left = eggs % boxSize;
    printf("%d boxes, %d eggs left\n", boxes, left);
    return 0;
}
