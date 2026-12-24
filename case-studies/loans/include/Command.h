#ifndef LOANS_COMMAND_H
#define LOANS_COMMAND_H

#include "List.h"

/*
 * Run the command in one line.
 * The line is split into words, so it is changed.
 * An invalid line prints an error message.
 */
void runCommand(struct LoanList *list, char *line);

#endif // LOANS_COMMAND_H
