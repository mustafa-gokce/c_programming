#include <stdio.h>

#include "Line.h"
#include "Number.h"

#define FILE_NAME "rides.txt"
#define LINE_SIZE 20

int main(void)
{
    // "r" reads a file that exists
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        fprintf(stderr, "Cannot read %s.\n", FILE_NAME);
        return 1;
    }

    // read the first line
    char line[LINE_SIZE] = "";
    int result = readLine(line, LINE_SIZE, file);

    // use a line, then read the next
    int total = 0;
    int lineNumber = 0;
    while (result != LINE_END) {
        ++lineNumber;

        // every line has to be a number
        int distance = 0;
        if (result == LINE_TOO_LONG || !readNumber(line, &distance)) {
            fprintf(stderr, "Line %d is not a number.\n", lineNumber);
            fclose(file);
            return 1;
        }

        // add this ride
        total += distance;
        result = readLine(line, LINE_SIZE, file);
    }

    // the end of the file, or an error?
    if (ferror(file) != 0) {
        fprintf(stderr, "Cannot read %s.\n", FILE_NAME);
        fclose(file);
        return 1;
    }

    // show the sum of all rides
    fclose(file);
    printf("Total: %d kilometres\n", total);
    return 0;
}
