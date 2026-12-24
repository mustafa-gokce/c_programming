#ifndef LOG_LOG_H
#define LOG_LOG_H

#include <stdio.h>

/*
 * Print a message with its file and line.
 * Without -DDEBUG the macro is empty.
 */
#ifdef DEBUG
#define LOG(text) printf("%s:%d: %s\n", __FILE__, __LINE__, (text))
#else
#define LOG(text)
#endif

#endif // LOG_LOG_H
