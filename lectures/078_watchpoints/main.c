#include <stdio.h>

int main(void)
{
    // the values of one player
    int score = 7;
    const int lifeCount = 3;

    // a pointer to score
    int *place = &score;

    // print the values at the start
    printf("score %d\n", score);
    printf("lives %d\n", lifeCount);

    // add one point through place
    *place = *place + 1;

    // print the values at the end
    printf("score %d\n", score);
    printf("lives %d\n", lifeCount);
    return 0;
}
