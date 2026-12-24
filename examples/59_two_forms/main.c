#include <stdio.h>

#define TEXT_FILE "number.txt"
#define BINARY_FILE "number.bin"

int main(void)
{
    // one number, stored in two forms
    const int number = 1000000;

    // as text: one byte for each digit
    FILE *file = fopen(TEXT_FILE, "w");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", TEXT_FILE);
        return 1;
    }
    const int length = fprintf(file, "%d", number);
    if (fclose(file) != 0) {
        fprintf(stderr, "Cannot write %s.\n", TEXT_FILE);
        return 1;
    }
    printf("%s: %d bytes\n", TEXT_FILE, length);

    // "wb": the bytes of the variable
    file = fopen(BINARY_FILE, "wb");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", BINARY_FILE);
        return 1;
    }
    const size_t writtenCount = fwrite(&number, sizeof(number), 1, file);
    if (fclose(file) != 0 || writtenCount != 1) {
        fprintf(stderr, "Cannot write %s.\n", BINARY_FILE);
        return 1;
    }
    printf("%s: %zu bytes\n", BINARY_FILE, sizeof(number));

    // the digits become a number again
    file = fopen(TEXT_FILE, "r");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", TEXT_FILE);
        return 1;
    }
    int fromText = 0;
    const int foundCount = fscanf(file, "%d", &fromText);
    fclose(file);
    if (foundCount != 1) {
        fprintf(stderr, "Cannot read %s.\n", TEXT_FILE);
        return 1;
    }
    printf("From text: %d\n", fromText);

    // "rb": the bytes go into a variable
    file = fopen(BINARY_FILE, "rb");
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s.\n", BINARY_FILE);
        return 1;
    }
    int fromBytes = 0;
    const size_t readCount = fread(&fromBytes, sizeof(fromBytes), 1, file);
    fclose(file);
    if (readCount != 1) {
        fprintf(stderr, "Cannot read %s.\n", BINARY_FILE);
        return 1;
    }
    printf("From bytes: %d\n", fromBytes);
    return 0;
}
