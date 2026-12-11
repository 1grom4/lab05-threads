#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} SharedData;

void *worker(void *arg)
{
    SharedData *data = (SharedData *)arg;

    data->value += 10;

    printf("Thread: value = %d, address = %p\n",
           data->value, (void *)&data->value);

    return NULL;
}

int main(void)
{
    pthread_t thread;

    SharedData *data = malloc(sizeof(SharedData));

    if (data == NULL) {
        return EXIT_FAILURE;
    }

    data->value = 100;

    pthread_create(&thread, NULL, worker, data);
    pthread_join(thread, NULL);

    printf("Main: value = %d, address = %p\n",
           data->value, (void *)&data->value);

    free(data);

    return EXIT_SUCCESS;
}
