#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define THREAD_COUNT 4
#define N 1000000

typedef struct {
    long start;
    long end;
    long result;
} Task;

void *calculate_sum(void *arg)
{
    Task *task = (Task *)arg;

    long sum = 0;

    for (long i = task->start; i <= task->end; i++) {
        sum += i;
    }

    task->result = sum;

    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];

    Task tasks[THREAD_COUNT] = {
        {1, 250000, 0},
        {250001, 500000, 0},
        {500001, 750000, 0},
        {750001, 1000000, 0}
    };

    long total = 0;

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, calculate_sum, &tasks[i]);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);

        printf("Thread %d: %ld\n", i + 1, tasks[i].result);

        total += tasks[i].result;
    }

    long expected = (long)N * (N + 1) / 2;

    printf("Total:    %ld\n", total);
    printf("Expected: %ld\n", expected);
    printf("Correct:  %s\n", total == expected ? "YES" : "NO");

    return EXIT_SUCCESS;
}
