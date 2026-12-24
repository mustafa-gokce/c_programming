#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "include/Pool.h"

#define PLACE_COUNT 1000
#define STEP_COUNT 20000000
#define OWNER_SIZE 8
#define SEED 1

struct Job
{
    int number;             // tells the jobs apart
    int pages;              // pages to print
    double price;           // in euros
    char owner[OWNER_SIZE]; // who sent it
};

/*
 * Get a new job from the pool, or from malloc when pool is NULL.
 * The caller frees it with giveJob.
 */
static struct Job *takeJob(struct Pool *pool);

/*
 * Give a job back to where it came from.
 */
static void giveJob(struct Pool *pool, struct Job *job);

/*
 * Add and remove jobs in a mixed order, and add their numbers to sum.
 * Without memory the answer is false.
 */
static bool runSteps(struct Pool *pool, long long *sum);

int main(void)
{
    struct Pool *pool = createPool(sizeof(struct Job), PLACE_COUNT);
    if (pool == NULL) {
        fprintf(stderr, "no memory for the pool\n");
        return 1;
    }

    // the same steps two times, and the clock before and after each
    long long mallocSum = 0;
    long long poolSum = 0;
    const clock_t mallocStart = clock();
    const bool isMallocDone = runSteps(NULL, &mallocSum);
    const clock_t poolStart = clock();
    const bool isPoolDone = runSteps(pool, &poolSum);
    const clock_t end = clock();
    destroyPool(pool);
    if (!isMallocDone || !isPoolDone) {
        return 1;
    }

    // clock counts in small ticks, so the division gives seconds
    printf("malloc: %.3f s\n", (double) (poolStart - mallocStart) / CLOCKS_PER_SEC);
    printf("pool:   %.3f s\n", (double) (end - poolStart) / CLOCKS_PER_SEC);
    if (mallocSum != poolSum) {
        printf("same sums: no\n");
        return 1;
    }
    printf("same sums: yes\n");
    return 0;
}

static struct Job *takeJob(struct Pool *pool)
{
    if (pool != NULL) {
        return takeBlock(pool);
    }

    // without a pool the memory comes from malloc
    struct Job *job = malloc(sizeof(*job));
    if (job == NULL) {
        fprintf(stderr, "no memory for a job\n");
    }
    return job;
}

static void giveJob(struct Pool *pool, struct Job *job)
{
    if (pool == NULL) {
        free(job);
        return;
    }
    giveBlock(pool, job);
}

static bool runSteps(struct Pool *pool, long long *sum)
{
    // the same seed gives both runs the same random places
    struct Job *places[PLACE_COUNT] = {NULL};
    bool isDone = true;
    srand(SEED);
    for (int step = 0; step < STEP_COUNT; ++step) {
        const int place = rand() % PLACE_COUNT;

        // an empty place gets a job, a full one loses its job
        if (places[place] == NULL) {
            places[place] = takeJob(pool);
            if (places[place] == NULL) {
                isDone = false;
                break;
            }
            places[place]->number = step;
        } else {
            *sum += places[place]->number;
            giveJob(pool, places[place]);
            places[place] = NULL;
        }
    }

    // the jobs that are left go back too, also after an error
    for (int place = 0; place < PLACE_COUNT; ++place) {
        if (places[place] != NULL) {
            giveJob(pool, places[place]);
        }
    }
    return isDone;
}
