#include <stdio.h>

#include "Cipher.h"
#include "Line.h"

#define LINE_SIZE 81 // room for 80 characters and '\0'

int main(void)
{
    // one short line must be typed in
    char line[LINE_SIZE] = "";
    printf("Text: ");
    if (readLine(line, LINE_SIZE, stdin) != LINE_READ) {
        fprintf(stderr, "Please type one short line.\n");
        return 1;
    }

    // encrypt the line and show it
    shiftText(line, SHIFT);
    printf("%s\n", line);
    return 0;
}
