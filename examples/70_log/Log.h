#ifndef LOG_LOG_H
#define LOG_LOG_H

#include <stdio.h>

// compiled with -DDEBUG: LOG prints a message, else it is empty
#ifdef DEBUG
#define LOG(text) printf("%s:%d: %s\n", __FILE__, __LINE__, (text))
#else
#define LOG(text)
#endif

#endif // LOG_LOG_H
