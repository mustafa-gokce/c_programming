#include <stdio.h>

#include "Minutes.h"

int main(void)
{
    // 1:30 is 90 minutes after midnight
    const int minutes = getMinutes(1, 30);
    if (minutes != 90) {
        printf("failed: expected 90, got %d\n", minutes);
        return 1;
    }
    return 0;
}
