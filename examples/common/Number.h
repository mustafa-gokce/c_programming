#ifndef COMMON_NUMBER_H
#define COMMON_NUMBER_H

#include <stdbool.h>

/*
 * Say whether the string is one whole number and nothing else.
 */
bool isNumber(const char text[]);

/*
 * Read one whole number from a string.
 * The answer says whether it worked.
 */
bool readNumber(const char *text, int *number);

#endif // COMMON_NUMBER_H
