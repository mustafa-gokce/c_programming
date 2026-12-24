#include <stdio.h>
#include <string.h>

// one bit for bold text
#define BOLD 0x01

// room for a short file name
#define NAME_SIZE 16

// a price as this course writes it
struct Price
{
    int cents; // price in cents
};

// typedef gives a type one short name
typedef struct
{
    int cents; // price in cents
} Cost;

int main(void)
{
    // the same member, two type names
    const struct Price ticket = {250};
    const Cost snack = {250};
    printf("%d %d\n", ticket.cents, snack.cents);

    // add one
    int count = 0;
    int visits = 0;
    count = count + 1;
    visits++;
    printf("%d %d\n", count, visits);

    // add five
    int sum = 10;
    int total = 10;
    sum = sum + 5;
    total += 5;
    printf("%d %d\n", sum, total);

    // set a bit
    unsigned int style = 0;
    unsigned int flags = 0;
    style = style | BOLD;
    flags |= BOLD;
    printf("%u %u\n", style, flags);

    // choose the larger number
    const int left = 3;
    const int right = 7;
    int larger = left;
    if (right > left) {
        larger = right;
    }
    const int top = right > left ? right : left;
    printf("%d %d\n", larger, top);

    // NULL means that there is no dot
    const char *dot = strchr("notes", '.');
    if (dot == NULL) {
        printf("no dot\n");
    }
    if (!dot) {
        printf("no dot\n");
    }

    // read a value, then move on
    const int values[] = {4, 8};
    const int *place = values;
    const int *next = values;
    const int one = *place;
    ++place;
    const int other = *next++;
    printf("%d %d\n", one, other);
    printf("%d %d\n", *place, *next);

    // do runs the body before the test
    int low = 0;
    while (low < 3) {
        ++low;
    }
    int high = 0;
    do {
        ++high;
    } while (high < 3);
    printf("%d %d\n", low, high);

    // count the letters of a name
    const char *name = "Ada";
    int length = 0;
    while (name[length] != '\0') {
        ++length;
    }
    int letters = 0;
    for (; name[letters] != '\0'; ++letters)
        ;
    printf("%d %d\n", length, letters);

    // snprintf knows the size of the array
    char safe[NAME_SIZE] = "";
    snprintf(safe, sizeof(safe), "%s.txt", "log");

    // strcpy and strcat do not know it
    char quick[NAME_SIZE] = "";
    strcpy(quick, "log");
    strcat(quick, ".txt");
    printf("%s %s\n", safe, quick);
    return 0;
}
