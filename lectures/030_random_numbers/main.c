#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    // set the seed, it is another one in each second
    srand((unsigned int) time(NULL));

    // start without a throw
    int dice = 0;
    int throwCount = 0;

    // throw until a six comes
    while (dice != 6) {
        // the remainder is 0 to 5, plus 1 it is a number of the die
        dice = rand() % 6 + 1;
        ++throwCount;
        printf("%d ", dice);
    }

    // show how long it took
    printf("\nthrows: %d\n", throwCount);
    return 0;
}
