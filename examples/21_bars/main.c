#include <stdio.h>

void printBar(const int length, const char sign)
{
    // one sign for each ticket
    for (int place = 0; place < length; ++place) {
        printf("%c", sign);
    }

    // the number after the bar
    printf(" %d\n", length);
}

void printDay(const int morning, const int evening)
{
    printBar(morning, '-');
    printBar(evening, '#');
}

int main(void)
{
    // tickets sold on Friday
    printDay(8, 15);

    // tickets sold on Saturday
    const int saturdayMorning = 12;
    const int saturdayEvening = 20;
    printDay(saturdayMorning, saturdayEvening);
    return 0;
}
