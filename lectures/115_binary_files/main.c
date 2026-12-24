#include <stdbool.h>
#include <stdio.h>

#define TEXT_FILE "number.txt"   // file with the number as text
#define BINARY_FILE "number.bin" // file with the number as bytes

#define OPEN_MESSAGE "Cannot open %s.\n"   // answer when a file cannot be opened
#define WRITE_MESSAGE "Cannot write %s.\n" // answer when a file cannot be written
#define READ_MESSAGE "Cannot read %s.\n"   // answer when a file holds no number

/*
 * Write a number as text, one byte for each digit.
 * The result says whether it worked.
 */
static bool writeText(int number);

/*
 * Write the bytes of a number.
 * The result says whether it worked.
 */
static bool writeBytes(int number);

/*
 * Read the number from its digits.
 * The result says whether it worked.
 */
static bool readText(int *number);

/*
 * Read the number from its bytes.
 * The result says whether it worked.
 */
static bool readBytes(int *number);

int main(void)
{
    // number must be written as text
    const int number = 1000000;
    if (!writeText(number)) {
        return 1;
    }

    // number must be written as bytes
    if (!writeBytes(number)) {
        return 1;
    }

    // number must be found in the text
    int fromText = 0;
    if (!readText(&fromText)) {
        return 1;
    }

    // show the number from the text
    printf("From text: %d\n", fromText);

    // number must be found in the bytes
    int fromBytes = 0;
    if (!readBytes(&fromBytes)) {
        return 1;
    }

    // show the number from the bytes
    printf("From bytes: %d\n", fromBytes);
    return 0;
}

static bool writeText(const int number)
{
    // file must open, "w" writes text
    FILE *file = fopen(TEXT_FILE, "w");
    if (file == NULL) {
        fprintf(stderr, OPEN_MESSAGE, TEXT_FILE);
        return false;
    }

    // write one byte for each digit
    const int length = fprintf(file, "%d", number);

    // file must close, a full disk may show only now
    if (fclose(file) != 0) {
        fprintf(stderr, WRITE_MESSAGE, TEXT_FILE);
        return false;
    }

    // show the size of the text
    printf("%s: %d bytes\n", TEXT_FILE, length);

    // the digits are in the file
    return true;
}

static bool writeBytes(const int number)
{
    // file must open, "wb" writes the bytes unchanged
    FILE *file = fopen(BINARY_FILE, "wb");
    if (file == NULL) {
        fprintf(stderr, OPEN_MESSAGE, BINARY_FILE);
        return false;
    }

    // one number must be written
    const size_t writtenCount = fwrite(&number, sizeof(number), 1, file);
    if (writtenCount != 1) {
        fprintf(stderr, WRITE_MESSAGE, BINARY_FILE);
        fclose(file);
        return false;
    }

    // file must close, a full disk may show only now
    if (fclose(file) != 0) {
        fprintf(stderr, WRITE_MESSAGE, BINARY_FILE);
        return false;
    }

    // show the size of the bytes
    printf("%s: %zu bytes\n", BINARY_FILE, sizeof(number));

    // the bytes are in the file
    return true;
}

static bool readText(int *number)
{
    // file must open, "r" reads text
    FILE *file = fopen(TEXT_FILE, "r");
    if (file == NULL) {
        fprintf(stderr, OPEN_MESSAGE, TEXT_FILE);
        return false;
    }

    // digits must give one number
    const int foundCount = fscanf(file, "%d", number);
    fclose(file);
    if (foundCount != 1) {
        fprintf(stderr, READ_MESSAGE, TEXT_FILE);
        return false;
    }

    // the digits are a number again
    return true;
}

static bool readBytes(int *number)
{
    // file must open, "rb" reads the bytes unchanged
    FILE *file = fopen(BINARY_FILE, "rb");
    if (file == NULL) {
        fprintf(stderr, OPEN_MESSAGE, BINARY_FILE);
        return false;
    }

    // one number must be read
    const size_t readCount = fread(number, sizeof(*number), 1, file);
    fclose(file);
    if (readCount != 1) {
        fprintf(stderr, READ_MESSAGE, BINARY_FILE);
        return false;
    }

    // the bytes are a number again
    return true;
}
