#include <stdio.h>

/*
 * Print the numbers down to 1, then End.
 */
static void countDown(int number);

int main(void)
{
    countDown(3);
    return 0;
}

static void countDown(const int number)
{
    // check the end condition
    if (number == 0) {
        printf("End\n");
        return;
    }

    // take one step towards the end
    printf("%d\n", number);
    countDown(number - 1);
}
