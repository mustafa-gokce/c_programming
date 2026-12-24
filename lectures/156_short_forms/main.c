#include <stdio.h>
#include <string.h>

#define BOLD 0x01       // one bit for bold text
#define MAXIMUM_COST 10 // cents
#define BONUS 5         // points that are added
#define LIMIT 3         // where the loops end

/*
 * A price as this course writes it.
 */
struct Price
{
    const int cents; // price in cents
};

/*
 * The same price, typedef gives its type one short name.
 */
typedef struct
{
    const int cents; // price in cents
} Cost;

/*
 * Count, add and set a bit, each in two forms.
 */
static void showAssignments(void);

/*
 * Choose a value and look at a pointer, each in two forms.
 */
static void showChoices(void);

/*
 * Read an array through a pointer in two forms.
 */
static void showPointers(void);

/*
 * Repeat something in two forms.
 */
static void showLoops(void);

int main(void)
{
    // print the same member of both types
    const struct Price ticket = {250};
    const Cost snack = {250};
    printf("%d %d\n", ticket.cents, snack.cents);

    // show the pairs of forms, both sides print the same
    showAssignments();
    showChoices();
    showPointers();
    showLoops();
    return 0;
}

static void showAssignments(void)
{
    // add one, this course writes ++count
    int count = 0;
    int visitCount = 0;
    count = count + 1;
    visitCount++;
    printf("%d %d\n", count, visitCount);

    // add the bonus, this course writes the second form
    int sum = 10;
    int total = 10;
    sum = sum + BONUS;
    total += BONUS;
    printf("%d %d\n", sum, total);

    // set a bit, this course writes the second form
    unsigned int style = 0;
    unsigned int flags = 0;
    style = style | BOLD;
    flags |= BOLD;
    printf("%u %u\n", style, flags);
}

static void showChoices(void)
{
    // choose the larger number
    const int left = 3;
    const int right = 7;
    int larger = left;
    if (right > left) {
        larger = right;
    }
    const int top = right > left ? right : left;
    printf("%d %d\n", larger, top);

    // cut a cost at its maximum, without braces one statement belongs to the if
    int cost = 12;
    int price = 12;
    if (cost > MAXIMUM_COST) {
        cost = MAXIMUM_COST;
    }
    if (price > MAXIMUM_COST)
        price = MAXIMUM_COST;
    printf("%d %d\n", cost, price);

    // look for a dot, NULL means that there is none
    const char *dot = strchr("notes", '.');
    if (dot == NULL) {
        printf("no dot\n");
    }
    if (!dot) {
        printf("no dot\n");
    }
}

static void showPointers(void)
{
    // read a value, then move on
    const int values[] = {4, 8};
    const int *place = values;
    const int *next = values;
    const int one = *place;
    ++place;
    const int other = *next++;
    printf("%d %d\n", one, other);
    printf("%d %d\n", *place, *next);
}

static void showLoops(void)
{
    // count to the limit, do runs the body before the test
    int low = 0;
    while (low < LIMIT) {
        ++low;
    }
    int high = 0;
    do {
        ++high;
    } while (high < LIMIT);
    printf("%d %d\n", low, high);

    // count the letters of a name
    const char *name = "Ada";
    int length = 0;
    while (name[length] != '\0') {
        ++length;
    }
    int letterCount = 0;
    for (; name[letterCount] != '\0'; ++letterCount)
        ;
    printf("%d %d\n", length, letterCount);
}
