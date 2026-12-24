#include <stdio.h>

#define ARGUMENT_COUNT 2 // the program's name and one file
#define ROW_SIZE 8       // the bytes of one row

#define MINIMUM_PRINTABLE 32  // the space, the first printable character
#define MAXIMUM_PRINTABLE 126 // the sign ~, the last printable character

/*
 * Print one row: the bytes in hex, then as characters.
 */
static void printRow(const unsigned char bytes[], int count);

int main(int argc, char *argv[])
{
    // name of the file must be given
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }

    // file must open, "rb" reads the bytes unchanged
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", argv[1]);
        return 1;
    }

    // print one row for each block of bytes
    unsigned char bytes[ROW_SIZE] = {0};
    size_t readCount = fread(bytes, 1, ROW_SIZE, file);
    while (readCount > 0) {
        printRow(bytes, (int) readCount);
        readCount = fread(bytes, 1, ROW_SIZE, file);
    }

    // file must be read up to its end
    if (ferror(file) != 0) {
        fprintf(stderr, "Cannot read %s.\n", argv[1]);
        fclose(file);
        return 1;
    }

    // close the file
    fclose(file);
    return 0;
}

static void printRow(const unsigned char bytes[], const int count)
{
    // print two hex digits for each byte
    for (int index = 0; index < ROW_SIZE; ++index) {
        // print the byte when the row has one
        if (index < count) {
            printf("%02x ", bytes[index]);
        }

        // print blanks to keep the columns
        else {
            printf("   ");
        }
    }

    // print the same bytes as characters
    printf(" ");
    for (int index = 0; index < count; ++index) {
        if (bytes[index] >= MINIMUM_PRINTABLE && bytes[index] <= MAXIMUM_PRINTABLE) {
            printf("%c", bytes[index]);
        } else {
            printf(".");
        }
    }
    printf("\n");
}
