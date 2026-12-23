#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    // another seed in each second
    srand((unsigned int) time(NULL));

    // no throw yet
    int dice = 0;
    int throwCount = 0;

    // throw until a six comes
    while (dice != 6) {
        dice = rand() % 6 + 1;
        ++throwCount;
        printf("%d ", dice);
    }

    // how long it took
    printf("\nthrows: %d\n", throwCount);
    return 0;
}
