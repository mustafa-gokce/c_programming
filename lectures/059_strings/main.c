#include <stdio.h>
#include <string.h>

int main(void)
{
    // three letters and '\0'
    const char fileType[] = "csv";

    // print each character and its number
    for (int index = 0; fileType[index] != '\0'; ++index) {
        printf("%c %d\n", fileType[index], fileType[index]);
    }

    // print the null terminator, its number is 0
    printf("%d\n", fileType[3]);

    // print the whole string, %s stops at '\0'
    printf("%s\n", fileType);

    // print the size of the array and the length of the string
    printf("size %zu, ", sizeof(fileType));
    printf("length %zu\n", strlen(fileType));
    return 0;
}
