#include "../include/Card.h"

#include <stdio.h>

#define VALUE_COUNT 2 // question and answer

bool parseCard(const char *line, struct Card *card)
{
    // NOTE: %23[^;] reads at most TEXT_SIZE - 1 characters, change both together
    struct Card parsed = {0};

    // line must hold two texts, %c finds a character behind them
    char rest = '\0';
    const int count = sscanf(line, "%23[^;];%23[^;]%c", parsed.question, parsed.answer, &rest);
    if (count != VALUE_COUNT) {
        return false;
    }

    // hand the card back
    *card = parsed;

    // the card has both texts
    return true;
}
