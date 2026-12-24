#ifndef COMMON_LINE_H
#define COMMON_LINE_H

#include <stdio.h>

/*
 * The result of reading one line.
 */
enum LineType {
    LINE_READ = 0,     // the line is complete
    LINE_END = 1,      // the input has ended
    LINE_TOO_LONG = 2, // the end of the line is lost
};

/*
 * Read one line without its new line.
 * The result says what happened.
 */
enum LineType readLine(char line[], int size, FILE *file);

#endif // COMMON_LINE_H
