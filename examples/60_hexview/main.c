#include <stdio.h>

// the program's name and one file
#define ARGUMENT_COUNT 2

// the bytes of one row
#define ROW_SIZE 8

// the printable characters
#define MINIMUM_PRINTABLE 32
#define MAXIMUM_PRINTABLE 126

/*
 * Print one row: the bytes in hex, then as characters.
 */
static void printRow(const unsigned char bytes[], int count);

int main(int argc, char *argv[])
{
    // the name of the file is needed
    if (argc != ARGUMENT_COUNT) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }

    // "rb": read the bytes unchanged
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", argv[1]);
        return 1;
    }

    // one row for each block of bytes
    unsigned char bytes[ROW_SIZE] = {0};
    size_t readCount = fread(bytes, 1, ROW_SIZE, file);
    while (readCount > 0) {
        printRow(bytes, (int) readCount);
        readCount = fread(bytes, 1, ROW_SIZE, file);
    }

    // the end of the file, or an error?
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
    // two hex digits for each byte
    for (int index = 0; index < ROW_SIZE; ++index) {
        if (index < count) {
            printf("%02x ", bytes[index]);
        } else {
            // blanks keep the columns
            printf("   ");
        }
    }

    // the same bytes as characters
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
