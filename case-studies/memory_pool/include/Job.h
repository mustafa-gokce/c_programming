#ifndef POOL_JOB_H
#define POOL_JOB_H

#define OWNER_SIZE 8 // room for 7 characters and '\0'

/*
 * One job for the printer.
 * Only the number is used, the other members give the job the size of a real one.
 */
struct Job
{
    int number;             // tells the jobs apart
    int pageCount;          // pages to print
    double price;           // in euros
    char owner[OWNER_SIZE]; // who sent it
};

#endif // POOL_JOB_H
