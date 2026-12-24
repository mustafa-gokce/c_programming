#include <stdio.h>

int main(void)
{
    // an array with its own copy
    char ownType[] = "csv";

    // a pointer to a string literal
    const char *fileType = "csv";

    // change one letter of the array
    ownType[0] = 't';

    // print both strings
    printf("array   %s\n", ownType);
    printf("pointer %s\n", fileType);
    return 0;
}
