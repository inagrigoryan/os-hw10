#include <stdio.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_spinlock_t spin;

void *worker(void *arg) {
    for (int i = 0; i < M; i++) {
        pthread_spin_lock(&spin);
        counter++;
        pthread_spin_unlock(&spin);
    }
    return NULL;
}


int main(void){

	pthread_t threads[N];
	pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE);

	for (int i = 0; i < N; i++)
		pthread_create(&threads[i], NULL, worker, NULL);

	for(int i = 0; i < N; i++) 
		pthread_join(threads[i], NULL);

	printf("Expected: %lld\n", (long long)N * M);
	printf("Actual:   %lld\n", counter);
	pthread_spin_destroy(&spin);


	return 0;
}
