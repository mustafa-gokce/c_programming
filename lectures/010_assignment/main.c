#include <stdio.h>

int main(void)
{
    int bookSize = 200;
    int pageCount = 0;
    pageCount = pageCount + 30;
    pageCount = pageCount + 25;
    pageCount = pageCount + 40;
    int left = bookSize - pageCount;
    printf("%d pages read\n", pageCount);
    printf("%d pages left\n", left);
    return 0;
}
