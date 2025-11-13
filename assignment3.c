#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *print_numbers(void *arg) {
    int id = *(int *)arg;
    for (int i = 1; i <= 5; i++) {
        printf("Thread %d: %d\n", id, i);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    int ids[3];

    for (int i = 0; i < 3; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, print_numbers, &ids[i]);
    }

    for (int i = 0; i < 3; i++) pthread_join(threads[i], NULL);

    return 0;
}

