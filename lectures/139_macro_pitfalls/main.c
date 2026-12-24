#include <stdio.h>

#define FACTOR 10 // number in front of the double
#define SIDE 3    // side of the square

/*
 * Get the double of x.
 * The brackets are missing on purpose.
 */
#define DOUBLE(x) x + x

/*
 * Get the square of x.
 * The text of x stands two times in the result.
 */
#define SQUARE(x) ((x) * (x))

static int callCount = 0; // calls of getSide

/*
 * Get the side of a square and count the call.
 */
static int getSide(void);

int main(void)
{
    // calculate ten times the double of 3
    const int total = FACTOR * DOUBLE(3);
    printf("%d\n", total);

    // call getSide, it stands once in the source text
    const int area = SQUARE(getSide());
    printf("%d, ", area);
    printf("calls = %d\n", callCount);
    return 0;
}

static int getSide(void)
{
    // count the call
    ++callCount;

    // expose the side
    return SIDE;
}
