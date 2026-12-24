#include <stdio.h>

/*
 * Count this call and print its number.
 */
static void printCall(void);

int main(void)
{
    // create local variables, they lie on the stack
    int price = 250;
    int quantity = 3;

    // create static variables, they lie in static memory
    static int stock = 40;
    static int saleCount = 0;

    // show the addresses of the local ones
    printf("price     %p\n", (void *) &price);
    printf("quantity  %p\n", (void *) &quantity);

    // show the addresses of the static ones
    printf("stock     %p\n", (void *) &stock);
    printf("saleCount %p\n", (void *) &saleCount);

    // call the function three times
    printCall();
    printCall();
    printCall();
    return 0;
}

static void printCall(void)
{
    // keep the value between two calls
    static int callCount = 0;

    // count and print this call
    ++callCount;
    printf("call %d\n", callCount);
}
