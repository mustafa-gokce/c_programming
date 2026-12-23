#ifndef COMMON_LINE_H
#define COMMON_LINE_H

#include <stdio.h>

/*
 * The results of readLine.
 */
#define LINE_READ 0     // the line is complete
#define LINE_END 1      // the input has ended
#define LINE_TOO_LONG 2 // the end of the line is lost

/*
 * Read one line without its new line.
 * The result says what happened.
 */
int readLine(char line[], int size, FILE *file);

#endif // COMMON_LINE_H
