#include "Rain.h"

int getSum(const int values[], const int count)
{
    // add one value after the other
    int sum = 0;
    for (int index = 0; index < count; ++index) {
        sum = sum + values[index];
    }

    // expose the sum
    return sum;
}

int getLargest(const int values[], const int count)
{
    // look for the largest value, -1 stays when there is none
    int largest = -1;
    for (int index = 0; index < count; ++index) {
        if (values[index] > largest) {
            largest = values[index];
        }
    }

    // expose the largest value
    return largest;
}

void reverse(int values[], const int count)
{
    // swap in pairs, up to the middle
    for (int index = 0; index < count / 2; ++index) {
        const int other = count - 1 - index;
        const int old = values[index];
        values[index] = values[other];
        values[other] = old;
    }
}
