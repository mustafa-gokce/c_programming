#include <stdio.h>

int main(void)
{
    // a variable and a pointer to it
    int score = 7;
    int *place = &score;

    // print the value of each variable
    printf("score  %d\n", score);
    printf("place  %p\n", (void *) place);

    // print the address of score
    printf("&score %p\n", (void *) &score);
    return 0;
}
