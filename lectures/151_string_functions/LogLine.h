#ifndef STRING_FUNCTIONS_LOG_LINE_H
#define STRING_FUNCTIONS_LOG_LINE_H

#include <stdbool.h>

/*
 * Check whether a line of the log begins with ERROR and a semicolon.
 */
bool isErrorLine(const char *line);

/*
 * Split a line at its semicolons into fields.
 * The fields stay in the line, so the line is changed.
 * The result is the number of fields, at most limit.
 */
int splitFields(char *line, char *fields[], int limit);

#endif // STRING_FUNCTIONS_LOG_LINE_H
