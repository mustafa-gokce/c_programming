#include <stdio.h>

#include "Cipher.h"
#include "Line.h"

// room for 80 characters, Enter and '\0'
#define LINE_SIZE 82

int main(void)
{
    // ask and read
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
