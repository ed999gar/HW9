#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3

void *thread_function(void *arg) {
    int thread_num = *(int *)arg;
    pthread_t tid = pthread_self();

    printf("Thread %d is running. pthread_id = %lu\n",
           thread_num, (unsigned long)tid);

    pthread_exit(NULL);
}

int main(void) {
    pthread_t threads[NUM_THREADS];
    int thread_nums[NUM_THREADS];
    int status;

    printf("Main thread: starting %d threads...\n", NUM_THREADS);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_nums[i] = i + 1;
        status = pthread_create(&threads[i], NULL, thread_function, &thread_nums[i]);
        if (status != 0) {
            fprintf(stderr, "Error: pthread_create failed for thread %d (code %d)\n",
                    i + 1, status);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        status = pthread_join(threads[i], NULL);
        if (status != 0) {
            fprintf(stderr, "Error: pthread_join failed for thread %d (code %d)\n",
                    i + 1, status);
            exit(EXIT_FAILURE);
        }
    }

    printf("Main thread: all threads have finished. Exiting program.\n");

    return 0;
}

