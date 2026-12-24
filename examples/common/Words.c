#include "Words.h"

int splitWords(char *line, char *words[], const int limit)
{
    // walk through the line
    int count = 0;
    char *place = line;
    while (count < limit) {
        // spaces become null terminators
        while (*place == ' ') {
            *place = '\0';
            ++place;
        }

        // no more words
        if (*place == '\0') {
            break;
        }

        // a word starts here
        words[count] = place;
        ++count;

        // go to the end of the word
        while (*place != ' ' && *place != '\0') {
            ++place;
        }
    }

    // end the last word
    *place = '\0';
    return count;
}
