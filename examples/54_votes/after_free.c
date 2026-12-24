#include <stdio.h>
#include <stdlib.h>

#define VOTE_COUNT 6

int main(void)
{
    // memory for six votes
    int *votes = malloc(VOTE_COUNT * sizeof(*votes));
    if (votes == NULL) {
        fprintf(stderr, "No memory.\n");
        return 1;
    }

    // every vote is a 5
    for (int index = 0; index < VOTE_COUNT; ++index) {
        votes[index] = 5;
    }

    // give the memory back
    free(votes);

    // wrong on purpose: use after free
    printf("last vote: %d\n", votes[VOTE_COUNT - 1]);

    // wrong on purpose: a second free
    free(votes);
    return 0;
}
