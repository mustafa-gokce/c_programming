#include "Words.h"

int splitWords(char *line, char *words[], const int limit)
{
    // walk through the line
    int count = 0;
    char *place = line;
    while (count < limit) {
        // turn the spaces in front of a word into null terminators
        while (*place == ' ') {
            *place = '\0';
            ++place;
        }

        // a word must start here
        if (*place == '\0') {
            break;
        }

        // keep the word and count it
        words[count] = place;
        ++count;

        // go to the end of the word
        while (*place != ' ' && *place != '\0') {
            ++place;
        }
    }

    // end the last word
    *place = '\0';

    // expose how many words were found
    return count;
}
