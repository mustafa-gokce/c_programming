#ifndef COMMON_LINE_H
#define COMMON_LINE_H

#include <stdio.h>

// the results of readLine
#define LINE_READ 0
#define LINE_END 1
#define LINE_TOO_LONG 2

/*
 * Read one line without its new line.
 * The result says what happened.
 */
int readLine(char line[], int size, FILE *file);

#endif // COMMON_LINE_H
