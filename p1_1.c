#include <stdio.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;

void *worker(void *arg) {
    for (int i = 0; i < M; i++) {
        counter++;
    }
    return NULL;
}

int main(void) {
    pthread_t threads[N];

    for (int i = 0; i < N; i++)
        pthread_create(&threads[i], NULL, worker, NULL);

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    printf("Expected: %lld\n", (long long)N * M);
    printf("Actual:   %lld\n", counter);
    return 0;
}
