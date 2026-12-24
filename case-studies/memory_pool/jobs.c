#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "include/Job.h"
#include "include/Pool.h"

#define PLACE_COUNT 1000    // places for jobs
#define STEP_COUNT 20000000 // steps in one run
#define SEED 1              // start of the random numbers

#define MEMORY_MESSAGE "Not enough memory.\n" // answer when there is no memory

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
 * Missing memory is reported, and the result is false.
 */
static bool runSteps(struct Pool *pool, int64_t *sum);

int main(void)
{
    // pool must have memory
    struct Pool *pool = createPool(sizeof(struct Job), PLACE_COUNT);
    if (pool == NULL) {
        fprintf(stderr, MEMORY_MESSAGE);
        return 1;
    }

    // do the same steps two times, and read the clock before and after each
    int64_t mallocSum = 0;
    int64_t poolSum = 0;
    const clock_t mallocStart = clock();
    const bool mallocDone = runSteps(NULL, &mallocSum);
    const clock_t poolStart = clock();
    const bool poolDone = runSteps(pool, &poolSum);
    const clock_t end = clock();
    freePool(pool);

    // the run with malloc must reach its end
    if (!mallocDone) {
        return 1;
    }

    // the run with the pool must reach its end
    if (!poolDone) {
        return 1;
    }

    // show the seconds, clock counts in smaller ticks
    printf("malloc: %.3f s\n", (double) (poolStart - mallocStart) / CLOCKS_PER_SEC);
    printf("pool:   %.3f s\n", (double) (end - poolStart) / CLOCKS_PER_SEC);

    // both runs must have the same sum
    if (mallocSum != poolSum) {
        fprintf(stderr, "The sums are not the same.\n");
        return 1;
    }

    // tell that both runs did the same work
    printf("same sums: yes\n");
    return 0;
}

static struct Job *takeJob(struct Pool *pool)
{
    // take the next free block of the pool
    if (pool != NULL) {
        return takeBlock(pool);
    }

    // job must have memory, without a pool it comes from malloc
    struct Job *job = malloc(sizeof(*job));
    if (job == NULL) {
        return NULL;
    }

    // expose the job
    return job;
}

static void giveJob(struct Pool *pool, struct Job *job)
{
    // free a job that came from malloc
    if (pool == NULL) {
        free(job);
        return;
    }

    // give the block back, the pool knows it, so the result is not needed
    giveBlock(pool, job);
}

static bool runSteps(struct Pool *pool, int64_t *sum)
{
    // start with empty places
    struct Job *places[PLACE_COUNT] = {NULL};
    bool done = true;

    // set the seed, so both runs get the same random places
    srand(SEED);
    for (int step = 0; step < STEP_COUNT; ++step) {
        // put a job into an empty place
        const int place = rand() % PLACE_COUNT;
        if (places[place] == NULL) {
            // job must have memory
            places[place] = takeJob(pool);
            if (places[place] == NULL) {
                fprintf(stderr, MEMORY_MESSAGE);
                done = false;
                break;
            }

            // use the step as the number of the job
            places[place]->number = step;
        }

        // take the job out of a full place, its number goes into the sum
        else {
            *sum += places[place]->number;
            giveJob(pool, places[place]);
            places[place] = NULL;
        }
    }

    // give back the jobs that are left, also after an error
    for (int place = 0; place < PLACE_COUNT; ++place) {
        if (places[place] != NULL) {
            giveJob(pool, places[place]);
        }
    }

    // expose whether every step had its memory
    return done;
}
