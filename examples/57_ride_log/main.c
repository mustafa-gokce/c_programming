#include <stdio.h>

#define FILE_NAME "rides.txt"

int main(void)
{
    // ask for the kilometres of today
    int distance = 0;
    printf("Kilometres today: ");
    if (scanf("%d", &distance) != 1 || distance < 1) {
        fprintf(stderr, "Type a number above 0.\n");
        return 1;
    }

    // "a" adds at the end of the file
    FILE *file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", FILE_NAME);
        return 1;
    }

    // one ride on each line
    fprintf(file, "%d\n", distance);

    // a full disk may show only now
    if (fclose(file) != 0) {
        fprintf(stderr, "Cannot write %s.\n", FILE_NAME);
        return 1;
    }

    // the line is in the file
    printf("Added to %s.\n", FILE_NAME);
    return 0;
}
