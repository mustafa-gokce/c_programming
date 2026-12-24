#ifndef RULES_RULES_H
#define RULES_RULES_H

#include <stdbool.h>

/*
 * Count the values for which the rule is true.
 */
int countIf(const int values[], int count, bool (*rule)(int value));

/*
 * Check whether a value is even.
 */
bool isEven(int value);

/*
 * Check whether a value is below zero.
 */
bool isNegative(int value);

#endif // RULES_RULES_H
