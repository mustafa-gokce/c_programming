#ifndef COPY_COPY_H
#define COPY_COPY_H

/*
 * Copy a text into new memory.
 * Without memory the result is NULL.
 * The caller frees it.
 */
char *copyText(const char *text);

#endif // COPY_COPY_H
