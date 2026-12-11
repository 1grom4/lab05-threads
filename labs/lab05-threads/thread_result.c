#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

void *calculate(void *arg)
{
    int value = *(int *)arg;

    int *result = malloc(sizeof(int));

    if (result == NULL) {
        return NULL;
    }

    *result = value * value;

    return result;
}

int main(void)
{
    pthread_t thread;
    int value = 12;
    void *thread_result = NULL;

    pthread_create(&thread, NULL, calculate, &value);
    pthread_join(thread, &thread_result);

    if (thread_result == NULL) {
        return EXIT_FAILURE;
    }

    printf("Result: %d\n", *(int *)thread_result);

    free(thread_result);

    return EXIT_SUCCESS;
}
