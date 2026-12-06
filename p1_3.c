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
	if (pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE) != 0){
		fprintf(stderr, "pthread_spin_init failed\n");
		return 1;
	}

	for (int i = 0; i < N; i++){
		if (pthread_create(&threads[i], NULL, worker, NULL) != 0){
			fprintf(stderr, "pthread_create failed\n");
			return 1;
		}
	}

	for(int i = 0; i < N; i++) {
    		if (pthread_join(threads[i], NULL) != 0) {
        		fprintf(stderr, "pthread_join failed\n");
        		return 1;
    		}
	}
	
	printf("Expected: %lld\n", (long long)N * M);
	printf("Actual:   %lld\n", counter);
	
	if (pthread_spin_destroy(&spin) != 0){
	   	fprintf(stderr, "pthread_spin_destroy failed\n");
    		return 1;
	}


	return 0;
}
