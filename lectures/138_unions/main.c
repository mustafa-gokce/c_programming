#include <stdint.h>
#include <stdio.h>

#define BYTE_COUNT 4 // a uint32_t has four bytes

/*
 * Two members in the same memory.
 */
union Number
{
    uint32_t value;                  // one number
    unsigned char bytes[BYTE_COUNT]; // its four bytes
};

int main(void)
{
    // create a number, the braces set the first member
    const union Number number = {0x11223344};

    // show the size, the union is as large as one member
    printf("size: %zu\n", sizeof(number));
    printf("value: %X\n", number.value);

    // print the bytes, the one at the lowest address first
    printf("bytes:");
    for (int index = 0; index < BYTE_COUNT; ++index) {
        printf(" %X", number.bytes[index]);
    }
    printf("\n");
    return 0;
}
