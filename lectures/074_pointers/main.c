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

    // print the address of place itself
    printf("&place %p\n", (void *) &place);

    // read score through the pointer
    printf("*place %d\n", *place);

    // write to score through the pointer
    *place = 8;
    printf("score  %d\n", score);

    // let place point to another variable
    int bonus = 5;
    place = &bonus;
    printf("score  %d\n", score);
    printf("*place %d\n", *place);
    return 0;
}
