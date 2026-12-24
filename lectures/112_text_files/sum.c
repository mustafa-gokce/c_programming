#include <stdbool.h>
#include <stdio.h>

#include "Line.h"
#include "Number.h"

#define FILE_NAME "rides.txt" // file with one distance on each line
#define LINE_SIZE 20          // room for 19 characters and '\0'

#define READ_MESSAGE "Cannot read %s.\n"   // answer when the file cannot be read
#define LINE_MESSAGE "Line %d is wrong.\n" // answer to a wrong line

/*
 * Add up all rides of a file.
 * A line that is no number is reported, and the result is false.
 */
static bool addRides(FILE *file, int *total);

int main(void)
{
    // file must open, "r" reads a file that exists
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        fprintf(stderr, READ_MESSAGE, FILE_NAME);
        return 1;
    }

    // every line must be a number
    int total = 0;
    if (!addRides(file, &total)) {
        fclose(file);
        return 1;
    }

    // file must be read up to its end
    if (ferror(file) != 0) {
        fprintf(stderr, READ_MESSAGE, FILE_NAME);
        fclose(file);
        return 1;
    }

    // close the file
    fclose(file);

    // show the sum of all rides
    printf("Total: %d kilometres\n", total);
    return 0;
}

static bool addRides(FILE *file, int *total)
{
    // read the first line
    char line[LINE_SIZE] = "";
    enum LineType result = readLine(line, LINE_SIZE, file);

    // use a line, then read the next
    int sum = 0;
    int lineNumber = 0;
    while (result != LINE_END) {
        // count the line
        ++lineNumber;

        // line must not be too long
        if (result == LINE_TOO_LONG) {
            fprintf(stderr, LINE_MESSAGE, lineNumber);
            return false;
        }

        // line must be a number
        int distance = 0;
        if (!readNumber(line, &distance)) {
            fprintf(stderr, LINE_MESSAGE, lineNumber);
            return false;
        }

        // add this ride
        sum += distance;
        result = readLine(line, LINE_SIZE, file);
    }

    // hand the sum back
    *total = sum;

    // every line was a number
    return true;
}
