#include <stdio.h>

int main(void)
{
    char letter = 'A';
    printf("%c %d\n", letter, letter);
    int next = letter + 1;
    printf("%c %d\n", next, next);
    return 0;
}
