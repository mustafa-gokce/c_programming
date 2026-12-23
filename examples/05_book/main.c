#include <stdio.h>

int main(void)
{
    int bookSize = 200;
    int pages = 0;
    pages = pages + 30;
    pages = pages + 25;
    pages = pages + 40;
    int left = bookSize - pages;
    printf("%d pages read\n", pages);
    printf("%d pages left\n", left);
    return 0;
}
