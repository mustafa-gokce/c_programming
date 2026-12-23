#include <stdio.h>
#include <string.h>

int main(void)
{
    // three letters and '\0'
    const char fileType[] = "csv";

    // each character and its number
    for (int index = 0; fileType[index] != '\0'; ++index) {
        printf("%c %d\n", fileType[index], fileType[index]);
    }

    // the null terminator is number 0
    printf("%d\n", fileType[3]);

    // %s prints up to the '\0'
    printf("%s\n", fileType);

    // size of array, length of string
    printf("size %zu, ", sizeof(fileType));
    printf("length %zu\n", strlen(fileType));
    return 0;
}
