#include <stdio.h>

#include "include/Pool.h"

int main(void)
{
    // a size before and after rounding
    printf("24 becomes %zu\n", roundUp(24));
    printf("4 becomes %zu\n", roundUp(4));
    return 0;
}
