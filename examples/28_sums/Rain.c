#include "Rain.h"

int getSum(int values[], const int count)
{
    // add one value after the other
    int sum = 0;
    for (int index = 0; index < count; ++index) {
        sum = sum + values[index];
    }
    return sum;
}

int getLargest(int values[], const int count)
{
    // -1 stays when there is no value
    int largest = -1;
    for (int index = 0; index < count; ++index) {
        if (values[index] > largest) {
            largest = values[index];
        }
    }
    return largest;
}
