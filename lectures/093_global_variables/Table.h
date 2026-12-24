#ifndef MACHINE_TABLE_TABLE_H
#define MACHINE_TABLE_TABLE_H

#define NAME_SIZE 16    // room for 15 characters and '\0'
#define MACHINE_COUNT 3 // machines in the table

/*
 * One machine of the table.
 */
struct Machine
{
    const char name[NAME_SIZE]; // text for the output
    const int serviceInterval;  // hours between two services
    int timeSinceService;       // hours since the last service
};

/*
 * The machines of the program, Table.c defines them.
 */
extern struct Machine machines[MACHINE_COUNT];

#endif // MACHINE_TABLE_TABLE_H
