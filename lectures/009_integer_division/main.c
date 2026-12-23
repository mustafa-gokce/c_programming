#include <stdio.h>

int main(void)
{
    int eggCount = 100;
    int boxSize = 6;
    int boxCount = eggCount / boxSize;
    int left = eggCount % boxSize;
    printf("%d boxes, %d eggs left\n", boxCount, left);
    return 0;
}
