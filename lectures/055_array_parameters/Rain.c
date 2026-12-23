#include "Rain.h"

int getSum(int values[], const int count)
{
    // add one value after the other
    int sum = 0;
    for (int index = 0; index < count; ++index) {
        sum = sum + values[index];
    }

    // expose the sum
    return sum;
}

int getLargest(int values[], const int count)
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
