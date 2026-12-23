#include <stdio.h>

void printBar(const int length, const char sign)
{
    // print one sign for each ticket
    for (int place = 0; place < length; ++place) {
        printf("%c", sign);
    }

    // print the number after the bar
    printf(" %d\n", length);
}

void printDay(const int morning, const int evening)
{
    printBar(morning, '-');
    printBar(evening, '#');
}

int main(void)
{
    // show the tickets sold on Friday
    printDay(8, 15);

    // show the tickets sold on Saturday
    const int saturdayMorning = 12;
    const int saturdayEvening = 20;
    printDay(saturdayMorning, saturdayEvening);
    return 0;
}
