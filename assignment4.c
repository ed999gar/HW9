#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 5

int arr[SIZE] = {1, 2, 3, 4, 5};

void *square(void *arg) {
    int num = *(int *)arg;
    int result = num * num;
    printf("Square of %d is %d\n", num, result);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[SIZE];
    int nums[SIZE];

    for (int i = 0; i < SIZE; i++) {
        nums[i] = arr[i];
        pthread_create(&threads[i], NULL, square, &nums[i]);
    }

    for (int i = 0; i < SIZE; i++) pthread_join(threads[i], NULL);

    return 0;
}

