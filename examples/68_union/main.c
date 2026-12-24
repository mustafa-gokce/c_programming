#include <stdint.h>
#include <stdio.h>

// a uint32_t has four bytes
#define BYTE_COUNT 4

// two members in the same memory
union Number
{
    uint32_t value;                  // one number
    unsigned char bytes[BYTE_COUNT]; // its four bytes
};

int main(void)
{
    // the braces set the first member
    const union Number number = {0x11223344};

    // the union is as large as one member
    printf("size: %zu\n", sizeof(number));
    printf("value: %X\n", number.value);

    // the byte at the lowest address first
    printf("bytes:");
    for (int index = 0; index < BYTE_COUNT; ++index) {
        printf(" %X", number.bytes[index]);
    }
    printf("\n");
    return 0;
}
