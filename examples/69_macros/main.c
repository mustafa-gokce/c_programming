#include <stdio.h>

// no brackets: a mistake on purpose
#define DOUBLE(x) x + x

// x stands two times in the result
#define SQUARE(x) ((x) * (x))

// calls of getSide
static int callCount = 0;

/*
 * Get the side of a square and count the call.
*/
static int getSide(void);

int main(void)
{
    // ten times the double of 3
    const int total = 10 * DOUBLE(3);
    printf("%d\n", total);

    // one call in the source text
    const int area = SQUARE(getSide());
    printf("%d, ", area);
    printf("calls = %d\n", callCount);
    return 0;
}

static int getSide(void)
{
    ++callCount;
    return 3;
}
