#include <stdio.h>

void printAddress(void)
{
    printf("Example Shop\n");
    printf("12 Main Street\n");
    printf("Exampletown\n");
}

int main(void)
{
    printAddress();
    printf("\nOrder confirmation\n");
    printf("2 chairs: 90 euros\n\n");
    printAddress();
    return 0;
}
