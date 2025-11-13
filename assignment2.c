#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 8

int arr[SIZE] = {3, 7, 2, 9, 5, 1, 4, 6};

void *sum_part(void *arg) {
    int *range = (int *)arg;
    int start = range[0];
    int end = range[1];
    int sum = 0;
    for (int i = start; i < end; i++) sum += arr[i];
    printf("Sum of range %d to %d = %d\n", start, end - 1, sum);
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;
    int range1[2] = {0, SIZE / 2};
    int range2[2] = {SIZE / 2, SIZE};

    pthread_create(&t1, NULL, sum_part, range1);
    pthread_create(&t2, NULL, sum_part, range2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}

