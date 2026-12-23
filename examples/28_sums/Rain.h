#ifndef SUMS_RAIN_H
#define SUMS_RAIN_H

/*
 * Get the sum of count values.
 * No values give 0.
 */
int getSum(const int values[], int count);

/*
 * Get the largest of count values.
 * No value may be below 0.
 * No values give -1.
 */
int getLargest(const int values[], int count);

/*
 * Reverse the order of count values.
 * The array of the caller changes.
 */
void reverse(int values[], int count);

#endif // SUMS_RAIN_H
