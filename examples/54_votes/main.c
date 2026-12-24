#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    // how many votes are there
    int count = 0;
    printf("How many votes? ");
    if (scanf("%d", &count) != 1 || count < 1) {
        fprintf(stderr, "Not a valid count.\n");
        return 1;
    }

    // memory for this many values
    int *votes = malloc(count * sizeof(*votes));
    if (votes == NULL) {
        fprintf(stderr, "No memory.\n");
        return 1;
    }

    // one value for each vote
    for (int index = 0; index < count; ++index) {
        printf("Vote %d: ", index + 1);
        if (scanf("%d", &votes[index]) != 1) {
            fprintf(stderr, "Not a number.\n");
            free(votes);
            return 1;
        }
    }

    // add up all votes
    double sum = 0.0;
    for (int index = 0; index < count; ++index) {
        sum += votes[index];
    }

    // the average and where the array is
    printf("average: %.1f\n", sum / count);
    printf("votes at %p\n", (void *) votes);

    // give the memory back
    free(votes);
    return 0;
}
