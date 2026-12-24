#include <stdio.h>
#include <stdlib.h>

#define COUNT_MESSAGE "Not a valid count.\n" // answer to a wrong number of votes

/*
 * Get the average of all votes.
 */
static double getAverage(const int votes[], int count);

int main(void)
{
    // count must be a number
    int count = 0;
    printf("How many votes? ");
    if (scanf("%d", &count) != 1) {
        fprintf(stderr, COUNT_MESSAGE);
        return 1;
    }

    // count must be positive
    if (count < 1) {
        fprintf(stderr, COUNT_MESSAGE);
        return 1;
    }

    // memory must be there for this many values
    int *votes = malloc(count * sizeof(*votes));
    if (votes == NULL) {
        fprintf(stderr, "Not enough memory.\n");
        return 1;
    }

    // iterate over votes
    for (int index = 0; index < count; ++index) {
        // vote must be a number
        printf("Vote %d: ", index + 1);
        if (scanf("%d", &votes[index]) != 1) {
            fprintf(stderr, "That is not a number.\n");
            free(votes);
            return 1;
        }
    }

    // show the average and where the array is
    printf("average: %.1f\n", getAverage(votes, count));
    printf("votes at %p\n", (void *) votes);

    // give the memory back
    free(votes);
    return 0;
}

static double getAverage(const int votes[], const int count)
{
    // add up all votes
    double sum = 0.0;
    for (int index = 0; index < count; ++index) {
        sum += votes[index];
    }

    // expose the average
    return sum / count;
}
