#ifndef SORT_COMPARE_H
#define SORT_COMPARE_H

#define NAME_SIZE 16 // room for 15 characters and '\0'

/*
 * One machine to sort.
 */
struct Machine
{
    char name[NAME_SIZE]; // text for the output
    int hours;            // hours of work
};

/*
 * Compare two numbers for qsort: the smaller one comes first.
 */
int compareNumbers(const void *first, const void *second);

/*
 * Compare two machines for qsort: by hours, then by name.
 */
int compareMachines(const void *first, const void *second);

#endif // SORT_COMPARE_H
