#ifndef COMMON_WORDS_H
#define COMMON_WORDS_H

/*
 * Split a line at its spaces into words.
 * The words stay in the line, so the line is changed.
 * The result is the number of words, at most limit.
 */
int splitWords(char *line, char *words[], int limit);

#endif // COMMON_WORDS_H
