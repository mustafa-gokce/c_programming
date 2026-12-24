#ifndef ERROR_CODES_DECIMAL_H
#define ERROR_CODES_DECIMAL_H

#include <stdbool.h>

/*
 * Read one decimal number from a string.
 * The result says whether it worked.
 */
bool readDecimal(const char *text, double *number);

#endif // ERROR_CODES_DECIMAL_H
