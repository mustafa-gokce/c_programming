#include <stdio.h>
#include <string.h>

#define NAME_SIZE 20 // room for 18 characters, Enter and '\0'

/*
 * Print the top or bottom of the frame.
 */
static void printBorder(int length);

int main(void)
{
    // a line must be read, blanks included
    char name[NAME_SIZE] = "";
    printf("Name: ");
    if (fgets(name, NAME_SIZE, stdin) == NULL) {
        fprintf(stderr, "No name.\n");
        return 1;
    }

    // remove the new line at the end
    int length = (int) strlen(name);
    if (length > 0 && name[length - 1] == '\n') {
        --length;
        name[length] = '\0';
    }

    // print the name in its frame
    printBorder(length);
    printf("| %s |\n", name);
    printBorder(length);
    return 0;
}

static void printBorder(const int length)
{
    printf("+-");
    for (int index = 0; index < length; ++index) {
        printf("-");
    }
    printf("-+\n");
}
