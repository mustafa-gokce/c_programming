#include <stdio.h>

#define FILE_NAME "rides.txt"                       // file with one distance on each line
#define DISTANCE_MESSAGE "Type a number above 0.\n" // answer to a wrong distance

int main(void)
{
    // distance must be a number
    int distance = 0;
    printf("Kilometres today: ");
    if (scanf("%d", &distance) != 1) {
        fprintf(stderr, DISTANCE_MESSAGE);
        return 1;
    }

    // distance must be positive
    if (distance < 1) {
        fprintf(stderr, DISTANCE_MESSAGE);
        return 1;
    }

    // file must open, "a" adds at its end
    FILE *file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", FILE_NAME);
        return 1;
    }

    // write one ride on each line
    fprintf(file, "%d\n", distance);

    // file must close, a full disk may show only now
    if (fclose(file) != 0) {
        fprintf(stderr, "Cannot write %s.\n", FILE_NAME);
        return 1;
    }

    // tell the user that the line is in the file
    printf("Added to %s.\n", FILE_NAME);
    return 0;
}
