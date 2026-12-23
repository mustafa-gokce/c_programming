#ifndef SUMS_RAIN_H
#define SUMS_RAIN_H

/*
 * Get the sum of count values.
 * The result is 0 when there are no values.
 */
int getSum(const int values[], int count);

/*
 * Get the largest of count values.
 * No value may be below 0.
 * The result is -1 when there are no values.
 */
int getLargest(const int values[], int count);

/*
 * Reverse the order of count values.
 * The array of the caller changes.
 */
void reverse(int values[], int count);

#endif // SUMS_RAIN_H
