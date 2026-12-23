#ifndef LABEL_LABEL_H
#define LABEL_LABEL_H

// room for 11 characters and '\0'
#define LABEL_SIZE 12

/*
 * Write a label, the name and then the number, and cut it off when the array is too small.
 * The result is the length of the whole label, without '\0'.
 */
int getLabel(char label[], int size, const char name[], int number);

#endif // LABEL_LABEL_H
