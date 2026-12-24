#include "../include/Card.h"

#include <stdio.h>

// question and answer
#define VALUE_COUNT 2

bool parseCard(const char *line, struct Card *card)
{
    // %23[^;] takes up to 23 characters of one text
    struct Card parsed = {0};
    char rest = '\0';
    const int count = sscanf(line, "%23[^;];%23[^;]%c", parsed.question, parsed.answer, &rest);

    // %c finds a character behind the answer: 3 values
    if (count != VALUE_COUNT) {
        return false;
    }
    *card = parsed;
    return true;
}
