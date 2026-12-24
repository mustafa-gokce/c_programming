#include <stdio.h>
#include <stdlib.h>

#define VOTE_COUNT 6 // votes that are counted

int main(void)
{
    // memory must be there for six votes
    int *votes = malloc(VOTE_COUNT * sizeof(*votes));
    if (votes == NULL) {
        fprintf(stderr, "Not enough memory.\n");
        return 1;
    }

    // give every vote the value 5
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
